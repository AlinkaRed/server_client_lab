#include <iostream>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <semaphore.h>
#include <ctime>

struct SharedData {
    char command[100];
    char response[100];
};

const char* SHM_NAME = "/command_memory";
const char* SEM_CLIENT_NAME = "/sem_client";
const char* SEM_SERVER_NAME = "/sem_server";

int main() {
    sem_t *sem_client = sem_open(SEM_CLIENT_NAME, O_CREAT, 0644, 0);
    sem_t *sem_server = sem_open(SEM_SERVER_NAME, O_CREAT, 0644, 0);

    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd, sizeof(SharedData));

    SharedData* data = static_cast<SharedData*>(
        mmap(0, sizeof(SharedData), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0));

    std::cout << "Server is running. Waiting for command..." << std::endl;

    time_t startTime = time(nullptr);
    bool f = false;

    while (time(nullptr) - startTime < 30) {
	if (sem_trywait(sem_client) == 0) {
		f = true;
		break;
	}
	sleep(1);
    }

    if (!f) {
	std::cout << "Timeout!" << std::endl;
    }
    else {
   	 if (strcmp(data->command, "SET") == 0) {
       		 strcpy(data->response, "OK.SET");
   	 }
   	 else if (strcmp(data->command, "GET") == 0) {
       		 strcpy(data->response, "OK.GET");
    	 }
   	 else {
       		 strcpy(data->response, "ERROR");
   	 }

   	 sem_post(sem_server);

   	 std::cout << "Waiting for the client to complete..." << std::endl;
   	 sleep(3);
    }

    std::cout << "Server completed." << std::endl;

    munmap(data, sizeof(SharedData));
    close(shm_fd);
    sem_close(sem_client);
    sem_close(sem_server);
    shm_unlink(SHM_NAME);
    sem_unlink(SEM_CLIENT_NAME);
    sem_unlink(SEM_SERVER_NAME);

    return 0;
}


