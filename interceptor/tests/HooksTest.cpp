#include <gtest/gtest.h>
#include <winsock2.h>
#include "HookManager.h"

TEST(HooksTest, PatchTest) {
  EXPECT_NE(*reinterpret_cast<uint8_t *>(send), 0xE9);
  EXPECT_NE(*reinterpret_cast<uint8_t *>(recv), 0xE9);

  HookManager hook_manager;
  hook_manager.enable_all();
  SOCKET dummy_socket = 0;
  char buf[10];

  EXPECT_EQ(*reinterpret_cast<uint8_t *>(send), 0xE9);
  EXPECT_EQ(*reinterpret_cast<uint8_t *>(recv), 0xE9);

  send(dummy_socket, buf, 10, 0);
  recv(dummy_socket, buf, 10, 0);

  SUCCEED();
}
