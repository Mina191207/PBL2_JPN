#include "Fixture.h"
#include "domain/Time.h"
#include "pbl2/Application.h"
#include <cmath>
#include <iomanip>
#include <limits>

namespace fs = std::filesystem;
namespace {
using F = FsrsScheduler;
void near(double actual, double expected) {
    CHECK(std::abs(actual-expected) < 1e-11);
}

// Independent long double evaluation of py-fsrs v6.3.0 scheduler.py,
// no fuzz, 0.90. Elapsed whole days: 0,0,4,10,0,0,5.
// Intervals below are literal deadlines, never derived from the scheduler.
void vectors() {
    constexpr double d[] = {6.4133,5.112170705601055,2.118103970459016,1};
    constexpr double s[] = {.212,1.2931,2.3065,8.2956};
    constexpr int seconds[] = {60,330,600,691200};
    for (int i=0;i<4;++i) {
        auto x = F::schedule({},static_cast<Rating>(i+1),0);
        near(x.difficulty,d[i]);
        near(x.stability,s[i]);
        near(F::recall(s[i],s[i]),.9);
        CHECK(x.due == seconds[i] && x.step == (i==3 ? -1 : i==2 ? 1 : 0));
        CHECK(x.phase == (i==3 ? Phase::Review : Phase::Learning));
    }
    struct Row { const char* time; Rating grade; double r,d,s; const char* due; Phase phase; };
    const Row sequence[] = {
        {"01T00:00",Rating::Good,0,2.118103970459016,2.3065,"01T00:10",Phase::Learning},
        {"01T00:10",Rating::Good,1,2.111214235785395,2.3065,"03T00:10",Phase::Review},
        {"05T00:10",Rating::Hard,.857985789233074,4.748284761594571,10.654847829067485,"16T00:10",Phase::Review},
        {"15T00:10",Rating::Again,.904298188543537,8.259025282096595,1.431972417919207,"15T00:20",Phase::Relearning},
        {"15T00:20",Rating::Hard,1,8.829488222130704,.854194065884161,"15T00:35",Phase::Relearning},
        {"15T00:35",Rating::Good,1,8.815887103205411,.906874693154756,"16T00:35",Phase::Review},
        {"20T00:35",Rating::Easy,.750989539283111,8.405440122054489,6.281873060203767,"26T00:35",Phase::Review}
    };
    auto time = [](const char* t){ return utcSeconds(std::string("2026-01-")+t+":00Z"); };
    std::optional<MemoryState> x;
    for (const auto& row : sequence) {
        auto now = time(row.time);
        double r = x ? F::recall((now-x->last)/86400,x->stability) : 0;
        near(r,row.r);
        x = F::schedule(x,row.grade,now);
        near(x->difficulty,row.d);
        near(x->stability,row.s);
        CHECK(x->last == now && x->due == time(row.due) && x->phase == row.phase);
        std::cout << std::setprecision(14) << utcText(now) << ' ' << int(row.grade) << ' '
                  << x->difficulty << ' ' << x->stability << ' ' << r << ' ' << utcText(x->due) << '\n';
    }
    throws([&]{ F::schedule(x,Rating::Good,x->last-1); });
    throws([]{ F::schedule({},Rating::Easy,32535215999LL); });
    throws([]{ F::schedule({},Rating(5),0); });
    x->stability = 50000;
    CHECK(F::schedule(x,Rating::Easy,x->last).due-x->last == 36500LL*86400);
    x->stability = std::numeric_limits<double>::infinity();
    throws([&]{ F::schedule(x,Rating::Good,x->last); });
    x->stability = NAN;
    throws([&]{ F::schedule(x,Rating::Good,x->last); });
}

const ResourceId book("R479");
DataStore books() {
    auto data = fixture();
    data.vocabularies.emplace_back(book,LevelId("L001"),u8"図書館",u8"としょかん","library",
        PartOfSpeech::NOUN,u8"図書館の中で話をしてはいけない。");
    data.favorites.clear();
    data.favorites.emplace_back(FavoriteId("F001"),UserId("U002"),book);
    data.favorites.emplace_back(FavoriteId("F002"),UserId("U003"),book);
    data.rebuildIndexes();
    return data;
}
std::string bytes(const fs::path& file) {
    std::ifstream in(file,std::ios::binary);
    CHECK(in);
    return {std::istreambuf_iterator<char>(in),{}};
}
void queueOrder() {
    TempDirectory temp;
    auto data = books();
    const UserId user("U002");
    for (int i=3;i>=1;--i)
        data.favorites.emplace_back(FavoriteId("F00"+std::to_string(6-i)),user,ResourceId("R00"+std::to_string(i)));
    std::int64_t now = utcSeconds("2026-03-01T00:00:00Z");
    for (const char* id : {"R003","R002"})
        data.reviews.emplace(ReviewKey{user,ResourceId(id)},MemoryState{Phase::Review,-1,5,8,now-9*86400,now});
    data.reviews.emplace(ReviewKey{user,book},MemoryState{Phase::Review,-1,5,8,now-10*86400,now-86400});
    saveFixture(temp.path,data);
    Application app(7,[&]{return now;});
    CHECK(app.load(temp.path.u8string()).ok() && app.login("learner1","demo123").ok());
    auto summary = *app.reviewSummary().value;
    CHECK(summary.due==3 && summary.fresh==1);
    CHECK(app.startScheduledReview().ok());
    for (const char* id : {"R479","R002","R003","R001"}) {
        CHECK(app.review().value->current->resourceId == ResourceId(id));
        CHECK(!app.review().value->current->back && app.revealReview().ok());
        if (ResourceId(id)==book) {
            auto first = app.review().value->intervals;
            now += 5*86400;
            CHECK(!app.rateScheduled(Rating::Easy).ok() && !app.dirty());
            CHECK(first != app.review().value->intervals);
        }
        CHECK(app.rateScheduled(Rating::Again).save==SaveState::SAVED);
        CHECK(!app.rateScheduled(Rating::Again).ok());
    }
    CHECK(app.review().value->finished && app.review().value->ratingCount==4);
    now += 60;
    CHECK(app.startScheduledReview().ok() && app.review().value->current->resourceId==ResourceId("R001"));
    app.stopReview();
    CHECK(app.close().ok());
    DataStore restored;
    std::string error;
    CHECK(FileStorage{}.loadAll(temp.path.u8string(),restored,error));
    CHECK(restored.reviews.size()==4 && restored.reviews.at({user,book}).phase==Phase::Relearning);
}

void persistence() {
    TempDirectory temp, package;
    auto path = temp.path.u8string();
    auto file = temp.path/"review_state.txt";
    saveFixture(temp.path,books());
    CHECK(fs::remove(file));
    std::int64_t now = utcSeconds("2026-01-01T00:00:00Z");
    Application app(1,[&]{return now;});
    CHECK(app.load(path).ok() && app.login("learner1","demo123").ok());
    CHECK(app.reviewSummary().value->fresh==1 && app.startScheduledReview().ok());
    CHECK(!app.review().value->current->back && !app.rateScheduled(Rating::Easy).ok());
    CHECK(app.revealReview().ok() && !app.rateReview(true).ok());
    CHECK(app.review().value->intervals == std::array<std::int64_t,4>{60,330,600,691200});
    CHECK(!app.dirty() && !fs::exists(file));
    CHECK(fs::create_directory(file));
    CHECK(app.rateScheduled(Rating::Again).save==SaveState::PENDING);
    CHECK(app.review().value->saving && app.review().value->ratingCount==0);
    app.stopReview();
    CHECK(!app.rateScheduled(Rating::Good).ok() && !app.startReview().ok());
    CHECK(!app.retrySave().ok() && fs::remove(file));
    now += 59;
    CHECK(app.retrySave().save==SaveState::SAVED && app.review().value->ratingCount==1);
    CHECK(app.retrySave().save==SaveState::UNCHANGED && !app.startScheduledReview().ok());
    CHECK(app.reviewSummary().value->next==now+1);
    const auto saved = bytes(file);
    CHECK(app.startReview().ok() && app.revealReview().ok());
    CHECK(!app.rateScheduled(Rating::Good).ok() && app.rateReview(true).ok() && bytes(file)==saved);
    CHECK(app.removeFavorite(book).ok() && !app.reviewSummary().value->next);
    CHECK(app.addFavorite(book).ok() && app.reviewSummary().value->next==now+1);
    ++now;
    CHECK(app.reviewSummary().value->due==1 && app.startScheduledReview().ok());
    CHECK(app.login("learner2","demo123").ok() && !app.review().ok());
    CHECK(app.reviewSummary().value->fresh==1 && app.startScheduledReview().ok());
    CHECK(app.revealReview().ok() && app.rateScheduled(Rating::Easy).save==SaveState::SAVED);
    CHECK(!app.rateScheduled(Rating::Easy).ok() && app.close().ok());
    CHECK(app.load(path).ok() && app.login("learner1","demo123").ok());
    CHECK(app.reviewSummary().value->due==1);
    CHECK(app.login("admin","demo123").ok() && !app.startScheduledReview().ok());
    CHECK(app.exportPackage(package.path.u8string()).ok() && !fs::exists(package.path/"review_state.txt"));
    CHECK(!app.importPackage(package.path.u8string()).ok());
    CHECK(app.removeResource(book).ok() && bytes(file).empty());
    CHECK(app.close().ok());
    DataStore store;
    std::string error;
    CHECK(FileStorage{}.loadAll(path,store,error) && store.reviews.empty());
    auto data = books();
    data.questions.clear();
    data.grammars.clear();
    data.kanjis.clear();
    data.vocabularies.erase(data.vocabularies.begin());
    data.rebuildIndexes();
    CHECK(FileStorage{}.savePackage(package.path.u8string(),data,error));
    CHECK(app.load(path).ok() && app.login("admin","demo123").ok());
    CHECK(app.importPackage(package.path.u8string()).ok());
    CHECK(app.login("learner1","demo123").ok() && app.addFavorite(book).ok());
    CHECK(app.reviewSummary().value->fresh==1 && app.close().ok());
    auto original = books();
    const MemoryState exact{Phase::Review,-1,2.118103970459016,1.431972417919207,100,86500};
    original.reviews.emplace(ReviewKey{UserId("U002"),book},exact);
    saveFixture(temp.path,original);
    CHECK(FileStorage{}.loadAll(path,store,error));
    const auto roundTrip = store.reviews.at({UserId("U002"),book});
    CHECK(roundTrip.difficulty==exact.difficulty && roundTrip.stability==exact.stability);
    for (std::string row : {"U002|R479|Review||1|nan","U002|R479|Review||1|inf","U002|R479|Review||0|1",
        "U002|R479|Learning||1|2","U002|R479|Review|0|1|2","U002|R479|Other||1|1",
        "U009|R479|Review||1|2","U002|R999|Review||1|2","U002|R479|Relearning|1|1|2"}) {
        writeFile(file,row+"|2026-01-01T00:00:00Z|2026-01-02T00:00:00Z\n");
        CHECK(!app.load(path).ok());
    }
    writeFile(file,saved+saved);
    CHECK(!app.load(path).ok());
    writeFile(file,"U002|R479|Review||1|2|2026-01-01T00:00:00Z|2025-01-01T00:00:00Z\n");
    CHECK(!app.load(path).ok());
    CHECK(fs::remove(file) && fs::create_directory(file) && !app.load(path).ok());
}
}

int main(int argc,char** argv) {
    if (argc==3 && std::string(argv[1])=="--demo") {
        CHECK(fs::create_directory(argv[2]));
        auto data = books();
        auto now = utcSeconds(utcNow());
        data.reviews.emplace(ReviewKey{UserId("U002"),book},MemoryState{Phase::Review,-1,5,8,now-9*86400,now-86400});
        saveFixture(argv[2],data);
        return 0;
    }
    vectors();
    queueOrder();
    persistence();
}
