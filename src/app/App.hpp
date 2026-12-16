#pragma once

#include "../helpers/Memory.hpp"

#include <chrono>

namespace Hyprtoolkit {
    class CRepeatingTimer;
    class IBackend;
}

class CMainWindow;
class CSampler;

class CApp {
  public:
    CApp();
    ~CApp();

    // returns the exit code
    int run();

  private:
    void quit(int exitCode);

    // every interval, from now
    void                             startSampling(std::chrono::milliseconds interval);

    SP<Hyprtoolkit::IBackend>        m_backend;
    UP<CSampler>                     m_sampler;
    UP<CMainWindow>                  m_window;
    SP<Hyprtoolkit::CRepeatingTimer> m_sampleTimer;

    int                              m_exitCode = 0;
};
