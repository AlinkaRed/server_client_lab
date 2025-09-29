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
	sem_t *sem = sem_open(SEM_NAME, 0);

	if (sem == SEM_FAILED) {
		std::cerr << "Error semaphore" << std::endl;
		return 1;
	}

	int shm_fd = shm_open(SHM_NAME, O_RDWR, 0666);
	if (shm_fd == -1) {
		std::cerr << "Error shared data open" << std::endl;
		return 1;
	}

	SharedData* shared_data = static_cast<SharedData*>(mmap(0, sizeof(SharedData), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0));

	if (shared_data == MAP_FAILED) {
		std::cerr << "Error shared data" << std::endl;
		return 1;
	}

	std::cout << "Client connected" << std::endl;
	std::cout << "Enter the command: SET or GET" << std::endl;

	std::string input;
	std::getline(std::cin, input);

	strncpy(shared_data->command, input.c_str(), sizeof(shared_data->command) - 1);

	sem_post(sem);

	sleep(1);

	std::cout << "Server response: " << shared_data->response << std::endl;

	munmap(shared_data, sizeof(SharedData));
	close(shm_fd);
	sem_close(sem);

	std::cout << "Client completed execution" << std::endl;
	return 0;
}


