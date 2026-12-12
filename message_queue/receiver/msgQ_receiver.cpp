#include "msgQ_info.h"

static MessageQueue calib_cmd_q_id;

void *worker(void *args) {
  (void)args;

  msg_q_calib_cmd_t calib_msg;

  while (task_testcancel()) {
    memset(&calib_msg, 0, sizeof(msg_q_calib_cmd_t));
    int uiMsgSize = sizeof(msg_q_calib_cmd_t);

    int received =
        mq_receive(calib_cmd_q_id.msgQ, reinterpret_cast<char *>(&calib_msg),
                   uiMsgSize, nullptr);

    if (received == -1) {
      perror("mq_receive");
    } else {
      printf("Received %d bytes (expected %d)\n", received, uiMsgSize);
      printf("msg_type = %d\n", calib_msg.msg_type);
    }
  }

  return nullptr;
}

int main() {

  // Create and open message queue
  if (!create_and_open_queue(
          &calib_cmd_q_id, (char *)CALIBRATION_COMMAND_MSGQ_NAME,
          CALIBRATION_COMMAND_MSGQ_SIZE, CALIBRATION_COMMAND_MSGQ_NUM)) {
    printf("Failed to open message queue %s\n", CALIBRATION_COMMAND_MSGQ_NAME);
    return -1;
  }

  // Create worker thread
  pthread_t thread;

  const int ret = createThread(&thread, worker);
  if (ret != 0) {
    printf("Failed to create worker thread: %d\n", ret);
    return -1;
  }

  pthread_join(thread, nullptr);

  // Close message queue descriptor
  mq_close(calib_cmd_q_id.msgQ);
}
