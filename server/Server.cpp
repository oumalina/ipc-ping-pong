#include <iostream>
#include <string>
#include <fcntl.h>
#include <unistd.h>
#include <sys/file.h>
#include <cerrno>
#include <algorithm>
#include <cctype>

const char* FILE_PATH = "shared/communication.txt";

std::string toUpperCase(const std::string& str) {
    std::string result = str;

    std::transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) {
            return std::toupper(c);
        });

    return result;
}

int main() {
    int fd = open(FILE_PATH, O_RDWR | O_CREAT, 0666);

    if (fd == -1) {
        perror("Server: open");
        return 1;
    }

    std::cout << "Server started. Waiting for PING..." << std::endl;

    while (true) {
        if (flock(fd, LOCK_EX) == -1) {
            perror("Server: flock");
            close(fd);
            return 1;
        }

        char buffer[256] = {0};
        ssize_t bytesRead = pread(fd, buffer, sizeof(buffer) - 1, 0);

        if (bytesRead == -1) {
            perror("Server: read");
            flock(fd, LOCK_UN);
            close(fd);
            return 1;
        }

        std::string message(buffer);
        std::string normalizedMessage = toUpperCase(message);

        if (normalizedMessage.find("STATE=REQUEST") != std::string::npos && normalizedMessage.find("MESSAGE=PING") != std::string::npos) {
            std::cout << "Server received: PING" << std::endl;

            const std::string response =
                "STATE=RESPONSE\nMESSAGE=PONG\n";

            if (ftruncate(fd, 0) == -1) {
                perror("Server: ftruncate");
                flock(fd, LOCK_UN);
                close(fd);
                return 1;
            }

            if (pwrite(fd, response.c_str(), response.size(), 0) == -1) {
                perror("Server: write");
                flock(fd, LOCK_UN);
                close(fd);
                return 1;
            }

            std::cout << "Server sent: PONG" << std::endl;
        }

        if (flock(fd, LOCK_UN) == -1) {
            perror("Server: unlock");
            close(fd);
            return 1;
        }

        usleep(100000);
    }

    close(fd);
    return 0;
}