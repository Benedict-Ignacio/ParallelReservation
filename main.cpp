#include "venue.h"
#include <queue>
#include <ctime>
#include <cstdlib>
#include <pthread.h> // do -pthread when compiling
#include <chrono>

using std::chrono::high_resolution_clock;
using std::chrono::duration;
using std::chrono::duration_cast;

pthread_barrier_t barrier;

class Task {
    private:
        int id;
        int ntasks;
        int numRows;
        int numCols;
        std::vector<std::queue<int>*> queueList;
        std::vector<int> vacantSeat;
        Venue* myVenue;
    public:
        static void* runner(void* arg) {
            reinterpret_cast<Task*>(arg)->execute();
            return nullptr;
        }

        bool canFindVacantSeat(double partition) {
            for (int i = id*partition; i < (id+1)*partition; i++) {
                int currRow = i/numCols;
                int currCol = i%numCols;
                if (!myVenue->isOccupied(currRow, currCol)) {
                    vacantSeat.push_back(currRow);
                    vacantSeat.push_back(currCol);
                    return true;
                }
            }
            return false;
        }

        Task(int &id, int &ntasks, int &numRows, int &numCols, std::vector<std::queue<int>*> &queueList, Venue* myVenue) 
        : id(id), ntasks(ntasks), numRows(numRows), numCols(numCols), queueList(queueList), myVenue(myVenue) {}

        // Parallelized task to assign people to seats
        void execute() {
            // For each tick, assign a person to a seat (if available)
            double partition = (numRows*numCols) / static_cast<double>(ntasks);
            while (queueList.at(id)->size() > 0) {
                if (canFindVacantSeat(partition)) {
                    myVenue->setToOccupied(vacantSeat.at(0), vacantSeat.at(1), queueList.at(id)->front());
                    queueList.at(id)->pop();
                    vacantSeat.clear();
                }
                myVenue->nextTick(id*partition, (id+1)*partition);
            }
        }
};

int main(int argc, char* argv[]) {
    // argv arguments
    int numRows = std::stoi(argv[1]);
    int numCols = std::stoi(argv[2]);
    int totalQueueSize = std::stoi(argv[3]);
    int ntasks = 1;
    const char* env_tasks = ::getenv("SLURM_STEP_NUM_TASKS");
    if (env_tasks) {ntasks = std::stoi(env_tasks);}
    if (argc == 5) {ntasks = std::stoi(argv[4]);}

    // Initialize venue size
    Venue* myVenue = new Venue(numRows, numCols);

    // Set seed to a constant number for testing, use time() for true randomness
    std::srand(0);
    
    // Initialize single queue list
    std::vector<std::queue<int>*> queueList;

    // Split the single queue into smaller queues of equal size according to threads
    for (int i = 0; i < ntasks; i++) {
        queueList.push_back(new std::queue<int>);
    }
    // Use RNG to simulate variable task times
    for (int a = 0; a < totalQueueSize/ntasks; a++) {
        for (int b = 0; b < ntasks; b++) {
            queueList.at(b)->push(std::rand() % 50 + 30);
        }
    }
    for (int r = 0; r < totalQueueSize%ntasks; r++) {
        queueList.at(r)->push(std::rand() % 50 + 30);
    }

    myVenue->printMap();

    // Set up threading and barriers
    pthread_barrier_init(&barrier, nullptr, ntasks);

    std::vector<Task> tasks;
    for (int i = 0; i < ntasks; ++i) {
        tasks.emplace_back(i, ntasks, numRows, numCols, queueList, myVenue);
    }

    // Start clock
    high_resolution_clock::time_point begin = high_resolution_clock::now();

    std::vector<pthread_t> threads(tasks.size());
    if (ntasks > tasks.size()) {ntasks = tasks.size();}

    for (int i = 0; i < ntasks; i++) {
        int status = ::pthread_create(&threads[i], nullptr, Task::runner, &tasks[i]);
        if (status != 0) {
            ::perror("thread create");
            return 1;
        }
    }

    // Combine threads
    for (int i = 0; i < ntasks; i++) {
        pthread_join(threads[i], nullptr);
    }

    pthread_barrier_destroy(&barrier);

    // End clock
    auto timeSpan = duration_cast<duration<double>>(high_resolution_clock::now() - begin);

    myVenue->printMap();

    std::cout << "Number of threads: " << ntasks << std::endl;
    std::cout << "Runtime: " << timeSpan.count() << std::endl;

    // Memory cleanup
    delete myVenue;
    for (int i = 0; i < ntasks; i++) {
        delete queueList.at(i);
    }

    return 0;
}