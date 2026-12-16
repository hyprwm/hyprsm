#include "sampler/CommandLines.hpp"

#include <gtest/gtest.h>

#include <format>
#include <vector>

// what it reads, and how often
class CReads {
  public:
    CCommandLines::ReadFn read() {
        return [this](int32_t pid) {
            m_reads.emplace_back(pid);
            return std::format("{} --run {}", m_program, pid);
        };
    }

    std::vector<int32_t> m_reads;
    std::string          m_program = "bash";
};

TEST(CommandLines, readOnce) {
    CReads                           reads;
    CCommandLines                    commandLines{reads.read()};

    std::vector<Proc::SProcessUsage> processes = {{.pid = 10, .name = "bash"}, {.pid = 20, .name = "kworker", .kernel = true}};

    commandLines.fill(processes);
    commandLines.fill(processes);

    // kernel threads have none
    EXPECT_EQ(reads.m_reads, (std::vector<int32_t>{10}));
    EXPECT_EQ(processes[0].commandLine, "bash --run 10");
    EXPECT_EQ(processes[1].commandLine, "");
}

TEST(CommandLines, readAgainAfterExec) {
    CReads                           reads;
    CCommandLines                    commandLines{reads.read()};

    std::vector<Proc::SProcessUsage> processes = {{.pid = 10, .name = "bash"}};
    commandLines.fill(processes);

    // it forked, and ran something else
    reads.m_program   = "htop";
    processes[0].name = "htop";
    processes[0].commandLine.clear();
    commandLines.fill(processes);

    EXPECT_EQ(reads.m_reads, (std::vector<int32_t>{10, 10}));
    EXPECT_EQ(processes[0].commandLine, "htop --run 10");
}

TEST(CommandLines, forgetsGone) {
    CReads                           reads;
    CCommandLines                    commandLines{reads.read()};

    std::vector<Proc::SProcessUsage> processes = {{.pid = 10, .name = "bash"}};
    commandLines.fill(processes);

    // gone, then a new one with the same pid and name
    std::vector<Proc::SProcessUsage> none;
    commandLines.fill(none);
    commandLines.fill(processes);

    EXPECT_EQ(reads.m_reads, (std::vector<int32_t>{10, 10}));
}
