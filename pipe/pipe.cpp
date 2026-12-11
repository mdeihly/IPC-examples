
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <stdlib.h>
#include <string>

#include <sys/types.h> // pid_t, ssize_t
#include <sys/wait.h>  // waitpid, WIFEXITED, WEXITSTATUS
#include <unistd.h>    // pipe, fork, close, dup2, read, execvp, _exit

constexpr int EXEC_FAILED_EXIT_CODE = 127;

int main() {
  int pipeFds[2] = {-1, -1}; // pipe() writes a pair of int descriptors

  if (::pipe(pipeFds) != 0)
    exit(EXIT_FAILURE);

  const pid_t pid = ::fork();

  if (pid < 0) {
    std::cerr << "Error: fork failed: " << std::strerror(errno);
    ::close(pipeFds[0]);
    ::close(pipeFds[1]);

    exit(EXIT_FAILURE);
  }

  if (pid == 0) {
    // CHILD

    ::close(pipeFds[0]);

    ::dup2(pipeFds[1],
           STDOUT_FILENO); // redirects stdout to the pipe's write end.
    ::close(pipeFds[1]);

    char *argv[] = {const_cast<char *>("echo"),
                    const_cast<char *>("Hello from child"), nullptr};

    // Reached only if execvp fails.
    ::execvp(argv[0], argv);

    _exit(EXEC_FAILED_EXIT_CODE);
  }

  // PARENT

  ::close(pipeFds[1]);

  std::string output;
  char buffer[128];

  // PARENT
  std::cout << "[PARENT] PID: " << ::getpid() << ", CHILD PID: " << pid << '\n';

  while (true) {
    ssize_t n = ::read(pipeFds[0], buffer, sizeof(buffer));

    if (n < 0) {
      if (errno == EINTR)
        continue;

      break;

      std::cerr << "Error: reading child output failed: "
                << std::strerror(errno);
    }

    if (n == 0)
      break;

    std::cout << "[PARENT] Received " << n << " bytes from pipe\n";

    output.append(buffer, n);
  }

  ::close(pipeFds[0]);

  int status;
  ::waitpid(pid, &status, 0);

  std::cout << "Captured output: " << output;

  return EXIT_SUCCESS;
}
