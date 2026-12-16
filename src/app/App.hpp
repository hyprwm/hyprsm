#pragma once

#include "../helpers/Memory.hpp"

namespace Hyprtoolkit {
    class IBackend;
}

class CMainWindow;

class CApp {
  public:
    CApp();
    ~CApp();

    // returns the exit code
    int run();

  private:
    void                      quit(int exitCode);

    SP<Hyprtoolkit::IBackend> m_backend;
    UP<CMainWindow>           m_window;

    int                       m_exitCode = 0;
};
