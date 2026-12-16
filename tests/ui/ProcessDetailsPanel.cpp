#include "ui/ProcessDetailsPanel.hpp"
#include "i18n/Engine.hpp"
#include "proc/Connections.hpp"

#include <gtest/gtest.h>

using namespace UI;

TEST(ProcessDetailsPanel, connectionText) {
    I18n::initEngine();

    // only bound, it has no state
    EXPECT_EQ(connectionText({.protocol = Proc::PROTOCOL_UDP, .local = "*:5353"}), "UDP *:5353");

    // the state is in the system's language
    const auto CONNECTED = connectionText({.protocol = Proc::PROTOCOL_TCP, .local = "192.168.1.5:51234", .remote = "140.82.112.4:443", .state = Proc::CONNECTION_ESTABLISHED});
    EXPECT_TRUE(CONNECTED.starts_with("TCP 192.168.1.5:51234 → 140.82.112.4:443 · ")) << CONNECTED;
    EXPECT_TRUE(CONNECTED.ends_with(I18n::localize(I18n::TXT_KEY_CONNECTION_ESTABLISHED))) << CONNECTED;
}
