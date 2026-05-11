all: railway

railway: railway_sim.o railway_gui.o train_state.o
	g++ railway_sim.o railway_gui.o train_state.o -o railway -pthread -lGL -lGLU -lglut

railway_sim.o: railway_sim.cpp
	g++ -c railway_sim.cpp

railway_gui.o: railway_gui.cpp
	g++ -c railway_gui.cpp

train_state.o: train_state.cpp
	g++ -c train_state.cpp

clean:
	rm -f *.o railway train_log.txt

run: railway
	./railway
