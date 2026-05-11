#ifndef TRAIN_STATE_H
#define TRAIN_STATE_H

#include <vector>
#include <pthread.h>

enum TrainStatus { MOVING, WAITING, IN_TUNNEL };

struct TrainState {
    int id;
    float x;
    float y;
    TrainStatus status;
    int priority;
    bool counted;
};

struct TunnelQueue {
    int id;
    int priority;
};

extern std::vector<TrainState> trains;
extern pthread_mutex_t trainMutex;
extern int trainsPassed;

extern std::vector<TunnelQueue> waitingQueue;
extern pthread_mutex_t queueMutex;
extern pthread_cond_t queueCond;

extern bool isPaused;

#endif
