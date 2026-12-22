#include "queue.h"
#include <sys/event.h>
#include <unistd.h>

/**
 * Registers a file descriptor for read-readiness notifications on a kqueue.
 *
 * @param[in] kq The kqueue file descriptor to register with
 * @param[in] fd The file descriptor to watch for read events (EVFILT_READ)
 * @param[in] data Opaque pointer attached to the event, returned as udata on later events
 * @return 0 on success, -1 on failure (see kevent(2))
 * */
int register_event_listener(const int kq, const int fd, void *data) {
  struct kevent event;
  EV_SET(&event, fd, EVFILT_READ, EV_ADD, 0, 0, data);
  return kevent(kq, &event, 1, NULL, 0, NULL);
}