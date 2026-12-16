#pragma once

#include "../helpers/Memory.hpp"

#include <cstdint>

namespace Hyprtoolkit {
    class IElement;
}

namespace UI {
    //NOLINTNEXTLINE
    enum eProcessColumn : uint8_t {
        PROCESS_COLUMN_NAME = 0,
        PROCESS_COLUMN_PID,
        PROCESS_COLUMN_USER,
        PROCESS_COLUMN_CPU,
        PROCESS_COLUMN_MEMORY,
        PROCESS_COLUMN_DISK,
        PROCESS_COLUMN_GPU,

        // not a column, how many there are
        PROCESS_COLUMN_COUNT,
    };

    // every row is as tall, so the ones that can be seen are known without laying them out
    constexpr double PROCESS_ROW_HEIGHT = 24;

    // as wide as the column, with what's in it aligned like the column is. The name takes what the rest don't
    SP<Hyprtoolkit::IElement> processCell(eProcessColumn column, SP<Hyprtoolkit::IElement> content);
}
