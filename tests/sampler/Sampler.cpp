#include "sampler/Sampler.hpp"

#include <gtest/gtest.h>

#include <chrono>
#include <functional>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

// what would run on the loop
class CPosted {
  public:
    CSampler::PostFn post() {
        return [this](std::function<void()> fn) {
            std::scoped_lock lock(m_mutex);
            m_posted.emplace_back(std::move(fn));
        };
    }

    // false if nothing came in time
    bool waitForPosts() {
        const auto UNTIL = std::chrono::steady_clock::now() + std::chrono::seconds{10};

        while (std::chrono::steady_clock::now() < UNTIL) {
            {
                std::scoped_lock lock(m_mutex);
                if (!m_posted.empty())
                    return true;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds{5});
        }

        return false;
    }

    void run() {
        std::vector<std::function<void()>> posted;

        {
            std::scoped_lock lock(m_mutex);
            posted = std::exchange(m_posted, {});
        }

        for (const auto& fn : posted) {
            fn();
        }
    }

  private:
    std::mutex                         m_mutex;
    std::vector<std::function<void()>> m_posted;
};

// there's one from the start, the next one comes from the thread
TEST(Sampler, handsOverSamples) {
    CPosted  posted;
    CSampler sampler(posted.post());
    size_t   sampled = 0;

    auto     listener = sampler.m_events.sampled.listen([&sampled] { ++sampled; });

    EXPECT_FALSE(sampler.latest().processes.empty());
    EXPECT_EQ(sampler.memoryHistory().values().size(), 1);

    sampler.sample();
    ASSERT_TRUE(posted.waitForPosts());
    posted.run();

    EXPECT_EQ(sampled, 1);
    EXPECT_EQ(sampler.memoryHistory().values().size(), 2);
    EXPECT_EQ(sampler.cpuHistory().values().size(), 1);
}

TEST(Sampler, startsOverWithAnotherInterval) {
    CPosted  posted;
    CSampler sampler(posted.post());

    sampler.setInterval(2);
    EXPECT_EQ(sampler.historySeconds(), DEFAULT_HISTORY_LENGTH * 2);

    sampler.sample();
    ASSERT_TRUE(posted.waitForPosts());
    posted.run();

    EXPECT_EQ(sampler.memoryHistory().values().size(), 1);
}

// with a sample on its way that's never received
TEST(Sampler, stops) {
    CPosted posted;

    {
        CSampler sampler(posted.post());
        sampler.sample();
        ASSERT_TRUE(posted.waitForPosts());
    }

    // what's left over doesn't reach it
    posted.run();
}
