#pragma once
#include "pbl2/domain/ReviewCard.h"
#include "dsa/LinkedList.h"
#include <cstddef>
#include <optional>
#include <vector>
#include <array>
#include "domain/FsrsScheduler.h"

class ReviewSession {
    DoublyLinkedList<ReviewCard> pending_;
    std::optional<ReviewCard> current_;
    bool scheduled_, saving_ = false;
    std::array<MemoryState,4> options_{};
    bool revealed_ = false;
    std::size_t initial_ = 0;
    std::size_t ratings_ = 0;

    void advance();

  public:
    explicit ReviewSession(const std::vector<ReviewCard>& cards, bool scheduled = false);
    bool scheduled() const { return scheduled_; }
    bool saving() const { return saving_; }
    const auto& options() const { return options_; }
    void preview(std::optional<MemoryState> old, std::int64_t now);
    void stage() { saving_ = true; }
    void saved();
    const ReviewCard* current() const noexcept;
    bool reveal() noexcept;
    bool revealed() const noexcept;
    bool rate(bool remembered);
    bool finished() const noexcept;
    std::size_t remaining() const noexcept;
    std::size_t initialCount() const noexcept;
    std::size_t ratingCount() const noexcept;
    void stop() noexcept;
};
