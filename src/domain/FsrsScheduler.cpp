// Adapted from py-fsrs v6.3.0, fsrs/scheduler.py. See docs/py-fsrs-LICENSE.txt.
#include "domain/FsrsScheduler.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
constexpr double w[] = {0.212,1.2931,2.3065,8.2956,6.4133,0.8334,3.0194,0.001,1.8722,
    0.1666,0.796,1.4835,0.0614,0.2629,1.6483,0.6014,1.8729,0.5425,0.0912,0.0658,0.1542};
constexpr double decay = -w[20];
const double factor = std::pow(0.9, 1 / decay) - 1;
constexpr std::int64_t day = 86400, latest = 32535215999LL; // Windows CRT through 3000
double initial(int g) { return w[4] - std::exp(w[5] * (g - 1)) + 1; }

std::int64_t interval(double s) {
    const double days = std::clamp((s / factor) * factor, 1., 36500.);
    auto whole = static_cast<std::int64_t>(days);
    const double fraction = days - whole;
    if (fraction > .5 || (fraction == .5 && whole % 2)) ++whole; // ties to even
    return whole * day;
}

double update(double d, double s, int g, std::int64_t days) {
    if (!days) {
        double gain = std::exp(w[17]*(g-3+w[18])) * std::pow(s,-w[19]);
        return s * (g >= 3 ? std::max(gain,1.) : gain);
    }
    const double loss = 1 - FsrsScheduler::recall(days,s);
    if (g == 1)
        return std::min(w[11]*std::pow(d,-w[12])*(std::pow(s+1,w[13])-1)*std::exp(loss*w[14]),
                        s/std::exp(w[17]*w[18]));
    return s*(1 + std::exp(w[8])*(11-d)*std::pow(s,-w[9])*(std::exp(loss*w[10])-1)
                     *(g == 2 ? w[15] : g == 4 ? w[16] : 1.));
}
}

bool FsrsScheduler::valid(const MemoryState& x) {
    return x.difficulty >= 1 && x.difficulty <= 10 && x.stability >= .001 &&
        std::isfinite(x.stability) && x.last >= 0 && x.last < x.due && x.due <= latest &&
        x.due-x.last <= day*36500 &&
        ((x.phase == Phase::Review && x.step == -1) ||
         (x.phase == Phase::Learning && (x.step == 0 || x.step == 1)) ||
         (x.phase == Phase::Relearning && x.step == 0));
}

double FsrsScheduler::recall(double t, double s) {
    if (!std::isfinite(t) || t < 0 || !std::isfinite(s) || s < .001)
        throw std::invalid_argument("Invalid memory parameters");
    return std::pow(1 + factor*t/s, decay);
}

MemoryState FsrsScheduler::schedule(std::optional<MemoryState> old, Rating rating, std::int64_t now) {
    const int g = static_cast<int>(rating);
    if (g < 1 || g > 4 || now < 0 || now > latest || (old && (!valid(*old) || now < old->last)))
        throw std::invalid_argument("Check review state and system clock.");
    MemoryState x{Phase::Learning,0,initial(g),w[g-1],now,now};
    if (old) {
        x.phase = old->phase;
        x.step = old->step;
        const double d = old->difficulty;
        x.stability = std::max(update(d,old->stability,g,(now-old->last)/day),.001);
        x.difficulty = w[7]*initial(4) + (1-w[7])*(d+(10-d)*(-w[6]*(g-3))/9);
    }
    if (!std::isfinite(x.stability)) throw std::invalid_argument("Stability overflow");
    x.difficulty = std::clamp(x.difficulty,1.,10.);
    if (rating == Rating::Again) {
        if (x.phase == Phase::Review) x.phase = Phase::Relearning;
        x.step = 0;
        x.due += x.phase == Phase::Learning ? 60 : 600;
    } else if (rating == Rating::Hard && x.phase != Phase::Review) {
        x.due += x.phase == Phase::Relearning ? 900 : x.step == 0 ? 330 : 600;
    } else if (rating == Rating::Good && x.phase == Phase::Learning && x.step == 0) {
        x.step = 1;
        x.due += 600;
    } else {
        x.phase = Phase::Review;
        x.step = -1;
        x.due += interval(x.stability);
    }
    if (!valid(x)) throw std::invalid_argument("Review date out of range");
    return x;
}
