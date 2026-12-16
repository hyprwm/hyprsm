#include "App.hpp"

#include "../config/Settings.hpp"
#include "../helpers/Logger.hpp"
#include "../sampler/Sampler.hpp"
#include "../ui/MainWindow.hpp"

#include <algorithm>
#include <chrono>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/core/Timer.hpp>

using namespace Hyprtoolkit;

constexpr std::chrono::milliseconds SAMPLE_INTERVAL{1000};

// in ms, of what's remembered, it could've been edited into anything
constexpr int MIN_INTERVAL = 250;
constexpr int MAX_INTERVAL = 60000;

CApp::CApp() = default;

CApp::~CApp() = default;

int CApp::run() {
    auto data           = IBackend::SBackendCreationData();
    data.pLogConnection = makeShared<Hyprutils::CLI::CLoggerConnection>(*g_logger);
    data.pLogConnection->setName("hyprtoolkit");

    m_backend = IBackend::createWithData(data);
    if (!m_backend) {
        g_logger->log(LOG_CRIT, "Couldn't create a backend");
        return 1;
    }

    // where it was left, and there's something to show from the start
    const std::chrono::milliseconds INTERVAL{std::clamp(Config::settings()->getInt("interval", SAMPLE_INTERVAL.count()), MIN_INTERVAL, MAX_INTERVAL)};

    m_sampler = makeUnique<CSampler>();
    m_sampler->setInterval(std::chrono::duration<double>(INTERVAL).count());
    m_sampler->sample();

    m_window = makeUnique<CMainWindow>(m_backend, m_sampler);
    m_window->m_events.closed.listenStatic([this] { quit(0); });
    m_window->m_events.intervalPicked.listenStatic([this](int interval) {
        const std::chrono::milliseconds INTERVAL{interval};

        m_sampler->setInterval(std::chrono::duration<double>(INTERVAL).count());
        startSampling(INTERVAL);

        // what the history was of is gone, disks and the like come back with a sample
        m_sampler->sample();
    });

    if (!m_window->open()) {
        g_logger->log(LOG_CRIT, "Couldn't open a window");
        return 1;
    }

    startSampling(INTERVAL);

    m_backend->enterLoop();

    return m_exitCode;
}

void CApp::startSampling(std::chrono::milliseconds interval) {
    if (m_sampleTimer)
        m_sampleTimer->cancel();

    m_sampleTimer = m_backend->addRepeatingTimer(interval, [this] { m_sampler->sample(); });
}

void CApp::quit(int exitCode) {
    m_exitCode = exitCode;

    // not from a handler, whatever is calling us might get destroyed
    m_backend->addIdle([this] {
        m_sampleTimer->cancel();
        m_window.reset();
        m_backend->destroy();
    });
}
