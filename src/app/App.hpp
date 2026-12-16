#pragma once

#include "../helpers/Memory.hpp"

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
    void                             quit(int exitCode);

    SP<Hyprtoolkit::IBackend>        m_backend;
    UP<CSampler>                     m_sampler;
    UP<CMainWindow>                  m_window;
    SP<Hyprtoolkit::CRepeatingTimer> m_sampleTimer;

    int                              m_exitCode = 0;
};
