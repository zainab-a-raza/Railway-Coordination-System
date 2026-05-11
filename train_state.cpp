#include "train_state.h"

std::vector<TrainState> trains;
pthread_mutex_t trainMutex = PTHREAD_MUTEX_INITIALIZER;
int trainsPassed = 0;

std::vector<TunnelQueue> waitingQueue;
pthread_mutex_t queueMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t queueCond = PTHREAD_COND_INITIALIZER;

bool isPaused = false;
