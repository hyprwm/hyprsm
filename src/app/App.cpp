#include "App.hpp"

#include "../helpers/Logger.hpp"
#include "../sampler/Sampler.hpp"
#include "../ui/MainWindow.hpp"

#include <chrono>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/core/Timer.hpp>

using namespace Hyprtoolkit;

constexpr auto SAMPLE_INTERVAL = std::chrono::milliseconds{1000};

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

    // the backend outlives the sampler, whose thread is stopped first
    m_sampler = makeUnique<CSampler>([&backend = *m_backend](std::function<void()> fn) { backend.addIdle(fn); });

    m_window = makeUnique<CMainWindow>(m_backend, m_sampler);
    m_window->m_events.closed.listenStatic([this] { quit(0); });
    m_window->m_events.intervalPicked.listenStatic([this](int interval) {
        setInterval(std::chrono::milliseconds{interval});

        // what the history was of is gone, disks and the like come back with a sample
        m_sampler->sample();
    });

    if (!m_window->open()) {
        g_logger->log(LOG_CRIT, "Couldn't open a window");
        return 1;
    }

    setInterval(SAMPLE_INTERVAL);

    m_backend->enterLoop();

    return m_exitCode;
}

void CApp::setInterval(std::chrono::milliseconds interval) {
    if (m_sampleTimer)
        m_sampleTimer->cancel();

    m_sampler->setInterval(std::chrono::duration<double>(interval).count());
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
