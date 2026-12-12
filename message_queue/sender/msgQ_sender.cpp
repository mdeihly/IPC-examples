#include "msgQ_info.h"
#include <iostream>
#include <thread>

static MessageQueue calib_cmd_q_id;

int main() {

  // Create and open message queue
  if (!create_and_open_queue(
          &calib_cmd_q_id, (char *)CALIBRATION_COMMAND_MSGQ_NAME,
          CALIBRATION_COMMAND_MSGQ_SIZE, CALIBRATION_COMMAND_MSGQ_NUM)) {
    printf("Failed to open message queue %s\n", CALIBRATION_COMMAND_MSGQ_NAME);
    return -1;
  }

  msg_q_calib_cmd_t calib_msg;
  calib_msg.calib_cmd = SYS_CALIB_CMD;

  calib_msg.msg_type = 1;

  printf("SENDER: size=%zu, msg_type=%d, calib_cmd=%d\n", sizeof(calib_msg),
         calib_msg.msg_type, calib_msg.calib_cmd);

  while (true) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
    calib_msg.msg_type++;
    std::cout << "Sending message:"
              << " msg_type = " << calib_msg.msg_type
              << " size = " << sizeof(calib_msg) << std::endl;
    if (mq_send(calib_cmd_q_id.msgQ, reinterpret_cast<const char *>(&calib_msg),
                sizeof(calib_msg), 0) == -1) {
      std::cout << "error mq_send\n";
    }
  }

  // Close message queue descriptor
  mq_close(calib_cmd_q_id.msgQ);
}
