#include <iostream>
#include <string>
#include <fcntl.h>
#include <unistd.h>
#include <sys/file.h>
#include <cerrno>

const char* FILE_PATH = "shared/communication.txt";

int main() {
    int fd = open(FILE_PATH, O_RDWR | O_CREAT, 0666);

    if (fd == -1) {
        perror("Client: open");
        return 1;
    }

    std::cout << "Client started." << std::endl;

    const int MESSAGE_COUNT = 5;

    for (int i = 1; i <= MESSAGE_COUNT; ++i) {

        // Отправляем запрос
        while (true) {
            if (flock(fd, LOCK_EX) == -1) {
                perror("Client: flock");
                close(fd);
                return 1;
            }

            char buffer[256] = {0};
            ssize_t bytesRead = pread(fd, buffer, sizeof(buffer) - 1, 0);

            if (bytesRead == -1) {
                perror("Client: read");
                flock(fd, LOCK_UN);
                close(fd);
                return 1;
            }

            std::string message(buffer);

            if (message.empty() ||
                message.find("STATE=EMPTY") != std::string::npos) {

                const std::string request = "STATE=REQUEST\nMESSAGE=PING\n";
                //const std::string request = "STATE=REQUEST\nMESSAGE=HELLO\n"; // тест-кейс

                if (ftruncate(fd, 0) == -1 ||
                    pwrite(fd, request.c_str(), request.size(), 0) == -1) {
                    perror("Client: write");
                    flock(fd, LOCK_UN);
                    close(fd);
                    return 1;
                }

                std::cout << "Client sent: PING ("
                          << i << "/" << MESSAGE_COUNT << ")"
                          << std::endl;

                flock(fd, LOCK_UN);
                break;
            }

            if (flock(fd, LOCK_UN) == -1) {
                perror("Client: unlock");
                close(fd);
                return 1;
            }

            usleep(100000);
        }

        // Ожидаем ответ сервера
        while (true) {
            if (flock(fd, LOCK_EX) == -1) {
                perror("Client: flock");
                close(fd);
                return 1;
            }

            char buffer[256] = {0};
            ssize_t bytesRead = pread(fd, buffer, sizeof(buffer) - 1, 0);

            if (bytesRead == -1) {
                perror("Client: read");
                flock(fd, LOCK_UN);
                close(fd);
                return 1;
            }

            std::string message(buffer);

            // Проверяем ошибку сервера
            if (message.find("STATE=ERROR") != std::string::npos) {

                std::cout << "Client received server error:"
                          << std::endl;
                std::cout << message << std::endl;

                const std::string empty = "STATE=EMPTY\n";

                if (ftruncate(fd, 0) == -1 ||
                    pwrite(fd, empty.c_str(), empty.size(), 0) == -1) {
                    perror("Client: clear");
                    flock(fd, LOCK_UN);
                    close(fd);
                    return 1;
                }

                if (flock(fd, LOCK_UN) == -1) {
                    perror("Client: unlock");
                    close(fd);
                    return 1;
                }

                close(fd);
                return 1;
            }

            // Проверяем успешный ответ сервера
            if (message.find("STATE=RESPONSE") != std::string::npos) {

                std::cout << "Client received: PONG" << std::endl;

                const std::string empty = "STATE=EMPTY\n";

                if (ftruncate(fd, 0) == -1 ||
                    pwrite(fd, empty.c_str(), empty.size(), 0) == -1) {
                    perror("Client: clear");
                    flock(fd, LOCK_UN);
                    close(fd);
                    return 1;
                }

                if (flock(fd, LOCK_UN) == -1) {
                    perror("Client: unlock");
                    close(fd);
                    return 1;
                }

                break;
            }

            if (flock(fd, LOCK_UN) == -1) {
                perror("Client: unlock");
                close(fd);
                return 1;
            }

            usleep(100000);
        }
    }

    std::cout << "Client finished successfully!" << std::endl;

    close(fd);
    return 0;
}