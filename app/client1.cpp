#include <iostream>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <semaphore.h>

struct SharedData {
    char command[100];
    char response[100];
};

const char* SHM_NAME = "/command_memory";
const char* SEM_CLIENT_NAME = "/sem_client";
const char* SEM_SERVER_NAME = "/sem_server";

int main() {
    sem_t *sem_client = sem_open(SEM_CLIENT_NAME, 0);
    sem_t *sem_server = sem_open(SEM_SERVER_NAME, 0);

    if (sem_client == SEM_FAILED || sem_server == SEM_FAILED) {
        std::cerr << "Error: server is not running!" << std::endl;
        return 1;
    }

    int shm_fd = shm_open(SHM_NAME, O_RDWR, 0666);
    SharedData* data = static_cast<SharedData*>(
        mmap(0, sizeof(SharedData), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0));

    std::cout << "Client connected. Enter the command SET or GET: ";
    std::string cmd;
    std::getline(std::cin, cmd);

    strncpy(data->command, cmd.c_str(), sizeof(data->command) - 1);
    data->command[sizeof(data->command) - 1] = '\0';

    sem_post(sem_client);

    std::cout << "Waiting for the response from the server..." << std::endl;
    sem_wait(sem_server);

    std::cout << "Server response: " << data->response << std::endl;

    munmap(data, sizeof(SharedData));
    close(shm_fd);
    sem_close(sem_client);
    sem_close(sem_server);

    std::cout << "Client completed" << std::endl;
    return 0;
}


