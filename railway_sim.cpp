#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include "train_state.h"

sem_t tunnel;
float lanes[4] = {0.5f, 0.2f, -0.2f, -0.5f};
pthread_mutex_t logMutex = PTHREAD_MUTEX_INITIALIZER;

void logEvent(const std::string &msg) {
    pthread_mutex_lock(&logMutex);
    std::ofstream logFile("train_log.txt", std::ios::app);
    if (logFile.is_open()) {
        logFile << msg << std::endl;
        logFile.close();
    }
    pthread_mutex_unlock(&logMutex);
}

void* trainThread(void* arg) {
    int id = *((int*)arg);
    delete (int*)arg;

    float speed = 0.005f + ((rand() % 15) / 1000.0f);

    while(true) {

        if(isPaused) {
            usleep(10000);
            continue;
        }

        pthread_mutex_lock(&trainMutex);
        TrainState &train = trains[id];

        if(train.status == MOVING) {
            train.x += speed;

            if(train.x >= -0.20f && train.x < 0.15f) {
                train.status = WAITING;
                pthread_mutex_unlock(&trainMutex);

                pthread_mutex_lock(&queueMutex);
                waitingQueue.push_back({id, train.priority});

                while(true) {
                    auto it = std::max_element(
                        waitingQueue.begin(), waitingQueue.end(),
                        [](const TunnelQueue &a, const TunnelQueue &b){
                            return a.priority < b.priority;
                        });

                    if(it != waitingQueue.end() && it->id == id) {
                        if(sem_trywait(&tunnel) == 0) {
                            waitingQueue.erase(it);
                            pthread_mutex_unlock(&queueMutex);
                            break;
                        }
                    }
                    pthread_cond_wait(&queueCond, &queueMutex);
                }

                pthread_mutex_lock(&trainMutex);
                trains[id].status = IN_TUNNEL;

                logEvent("Train " + std::to_string(id) + " entered.");
                system("aplay enter.wav > /dev/null 2>&1 &");
            }
        }
        else if(train.status == IN_TUNNEL) {
            train.x += 0.006f;

            if(train.x >= 0.15f) {
                train.status = MOVING;
                sem_post(&tunnel);

                pthread_mutex_lock(&queueMutex);
                pthread_cond_broadcast(&queueCond);
                pthread_mutex_unlock(&queueMutex);

                logEvent("Train " + std::to_string(id) + " exited.");
                system("aplay exit.wav > /dev/null 2>&1 &");
            }
        }

        if(train.x > 1.2f) {
            if(!train.counted) {
                train.counted = true;
                trainsPassed++;
            }
            if(train.x > 1.5f) {
                train.x = -1.5f;
                train.counted = false;
                train.priority = rand() % 5 + 1;
                train.y = lanes[rand() % 4];
            }
        }

        pthread_mutex_unlock(&trainMutex);
        usleep(16000);
    }
    return NULL;
}

void startSimulation() {
    sem_init(&tunnel, 0, 1);
    const int NUM_TRAINS = 8;

    for(int i = 0; i < NUM_TRAINS; i++) {
        TrainState t;
        t.id = i;
        t.x = -1.0f - (static_cast<float>(rand() % 150) / 100.0f);
        t.y = lanes[rand() % 4];
        t.status = MOVING;
        t.priority = rand() % 5 + 1;
        t.counted = false;

        pthread_mutex_lock(&trainMutex);
        trains.push_back(t);
        pthread_mutex_unlock(&trainMutex);

        pthread_t thread;
        int* id_ptr = new int(i);
        pthread_create(&thread, NULL, trainThread, id_ptr);
        pthread_detach(thread);
    }
}
