#include <iostream>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <semaphore.h>

struct SharedData {
	char command[100];
	char response[100];
};

const char* SHM_NAME = "/command_memory";
const char* SEM_NAME = "/command_sem";

int main() {
	sem_t *sem = sem_open(SEM_NAME, O_CREAT, 0644, 0);

	if (sem == SEM_FAILED) {
		std::cerr << "Error semaphore" << std::endl;
		return 1;
	}

	int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666) ;
	if (shm_fd == -1) {
		std::cerr << "Error shared data size" << std::endl;
		return 1;
	}

	ftruncate(shm_fd, sizeof(SharedData));

	SharedData* shared_data = static_cast<SharedData*>(mmap(0, sizeof(SharedData), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0));

	if (shared_data == MAP_FAILED) {
		std::cerr << "Error shared data" << std::endl;
		return 1;
	}

	std::cout << "The server is running. Waiting for SET or GET commands..." << std::endl;

	sem_wait(sem);

	sleep(5);

	if (strcmp(shared_data->command, "SET") == 0)
		snprintf(shared_data->response, sizeof(shared_data->response), "OK.SET");
	else if (strcmp(shared_data->command, "GET") == 0)
		snprintf(shared_data->response, sizeof(shared_data->response), "OK.GET");
	else
		snprintf(shared_data->response, sizeof(shared_data->response), "ERROR");


	sleep(4);

	std::cout << "The server has completed execution" << std::endl;

	munmap(shared_data, sizeof(SharedData));
	close(shm_fd);
	sem_close(sem);

	shm_unlink(SHM_NAME);
	shm_unlink(SEM_NAME);

	return 0;
}


