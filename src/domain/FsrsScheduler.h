#pragma once
#include "pbl2/Rating.h"
#include <cstdint>
#include <optional>

enum class Phase { Learning, Review, Relearning };
struct MemoryState {
    Phase phase;
    int step; // -1 in Review
    double difficulty, stability;
    std::int64_t last, due; // UTC seconds since Unix epoch
};
class FsrsScheduler {
  public:
    static bool valid(const MemoryState& state);
    static double recall(double days, double stability);
    static MemoryState schedule(std::optional<MemoryState> previous, Rating rating, std::int64_t now);
};
