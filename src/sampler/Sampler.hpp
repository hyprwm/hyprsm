#pragma once

#include "SystemReader.hpp"

#include "../helpers/Memory.hpp"

#include <condition_variable>
#include <cstddef>
#include <functional>
#include <mutex>
#include <optional>
#include <stop_token>
#include <thread>
#include <vector>

#include <hyprutils/signal/Signal.hpp>

// what the system is doing, as of the latest sample, with some history of it. It's read on a thread of its own, reading can be slow
class CSampler {
  public:
    // runs a function on the loop's thread, from the sampler's
    using PostFn = std::function<void(std::function<void()>)>;

    // there's a sample from the start, the rest are handed over with post
    CSampler(PostFn post);
    ~CSampler() = default;

    CSampler(const CSampler&) = delete;
    CSampler(CSampler&&)      = delete;

    // sampled is emitted when it's done. Nothing if it's still busy with the last one
    void sample();

    // in seconds, how often it's sampled. The history starts over with the next sample, it'd mean something else
    void setInterval(double interval);

    // of the history, e.g. 60 when it's every second
    size_t         historySeconds() const;

    const SSample& latest() const;

    // what doesn't change, read once
    const Proc::SCpuInfo& cpuInfo() const;

    // 0 - 1, of all of the cores together. Empty until there are two samples to compare
    const CHistory& cpuHistory() const;

    // 0 - 1, of what there is
    const CHistory& memoryHistory() const;
    const CHistory& swapHistory() const;

    // in °C, of the hottest sensor
    const CHistory& temperatureHistory() const;

    // the physical ones, by name
    const std::vector<SDiskSample>& disks() const;

    // without loopback, by name
    const std::vector<SInterfaceSample>& interfaces() const;

    // the ones that say how busy they are, by name
    const std::vector<SGpuSample>& gpus() const;

    // the system's first, then peripherals'
    const std::vector<SBatterySample>& batteries() const;

    struct {
        Hyprutils::Signal::CSignalT<> sampled;
    } m_events;

  private:
    // on the thread, sampling when it's wanted
    void run(std::stop_token stop);

    // on the loop's, what the thread is done with
    void receive();

    // what the thread is done with, until it's received. It's gone with us, there might still be a post on the loop
    struct SInbox {
        std::mutex               mutex;
        std::optional<SSnapshot> snapshot;
    };

    PostFn m_post;

    // the thread's once it's running, apart from the cpu info which doesn't change
    CSystemReader m_reader;

    SSnapshot     m_snapshot;
    double        m_interval = 1;

    // what's asked of the thread
    std::mutex                  m_mutex;
    std::condition_variable_any m_wake;
    bool                        m_wanted       = false;
    bool                        m_busy         = false;
    bool                        m_resetHistory = false;

    ASP<SInbox>                 m_inbox = makeAtomicShared<SInbox>();

    // last, so it's stopped before what it uses is gone
    std::jthread m_thread;
};
