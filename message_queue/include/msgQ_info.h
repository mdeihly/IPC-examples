#ifndef _MSG_TYPES_H_
#define _MSG_TYPES_H_

#include <cerrno>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <mqueue.h>
#include <pthread.h>
#include <sched.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

/*----------------------------------------------------------
 * Calibration command message
 *----------------------------------------------------------*/

#define SYS_CALIB_CMD 25

typedef struct {
  int msg_type;  /* Message type: SYS_CALIB_CMD */
  int calib_cmd; /* Calibration command */
} msg_q_calib_cmd_t;

/*----------------------------------------------------------
 * Calibration command message queue configuration
 *----------------------------------------------------------*/

#define CALIBRATION_COMMAND_MSGQ_NAME "SysCalibCmdMQ"
#define CALIBRATION_COMMAND_MSGQ_NUM 5
#define CALIBRATION_COMMAND_MSGQ_SIZE sizeof(msg_q_calib_cmd_t)

/*----------------------------------------------------------
 * General message queue configuration
 *----------------------------------------------------------*/

#define MBXNAME_MAXSIZE 80
#define GOS_MAX_NAME_LEN 100

/*----------------------------------------------------------
 * Message queue descriptor
 *----------------------------------------------------------*/

typedef struct {
  char name[MBXNAME_MAXSIZE]; /* Queue name */
  mqd_t msgQ;                 /* POSIX message queue descriptor */
  void *stats;                /* Optional queue statistics */
} MessageQueue;

inline bool create_and_open_queue(MessageQueue *msQ_ptr, char *name,
                                  int dataLen, int slots) {
  char tmpName[GOS_MAX_NAME_LEN];
  struct mq_attr attr{};

  attr.mq_maxmsg = slots;
  attr.mq_msgsize = dataLen;
  attr.mq_flags = 0;

  sprintf(tmpName, "/%s", name);
  // Create message queue
  int oflags = O_RDWR; // open in read/write mode without creating
  mode_t mode = S_IRWXU | S_IRWXG | S_IRWXO;
  mqd_t mq = mq_open(tmpName, O_RDWR, mode, &attr);

  if (mq == (mqd_t)-1) // EACCES
  {
    printf("** Failed to attach\n");

    // if failed to attach, try to create
    oflags |= O_CREAT;
    mq = mq_open(tmpName, oflags, mode, &attr);
    if (mq == (mqd_t)-1) // EACCES
    {
      printf("** Failed to open MQ %s. errno=%d\n", tmpName, errno);
      return false;
    }
  } else {
    printf("mq_open successful: %d\n", (int)mq);
  }

  msQ_ptr->msgQ = mq;

  strncpy(msQ_ptr->name, name, sizeof(msQ_ptr->name) - 1);
  msQ_ptr->name[sizeof(msQ_ptr->name) - 1] = '\0';

  return true;
}

inline int task_testcancel() {
  pthread_testcancel();

  return 1;
}

inline int createThread(pthread_t *thread, void *(*worker)(void *)) {

  if (thread == nullptr || worker == nullptr)
    return -1;

  // create thread
  pthread_attr_t stAttr;
  //-------------------------------------/
  // Initialize thread attributes object /
  //-------------------------------------/
  if (pthread_attr_init(&stAttr) != 0) {
    return (-1);
  }

  //-----------------------------------/
  // threads scheduling policy defined /
  //-----------------------------------/
  if (pthread_attr_setinheritsched(&stAttr, PTHREAD_EXPLICIT_SCHED) != 0) {
    return (-1);
  }

  int ret = pthread_create(thread, &stAttr, worker, nullptr);

  //------------------------------/
  // Destroy the thread attribute /
  //------------------------------/
  pthread_attr_destroy(&stAttr);

  return ret;
}

#endif
