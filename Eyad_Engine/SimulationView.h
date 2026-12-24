#ifndef SIMULATION_VIEW_H
#define SIMULATION_VIEW_H

class SimulationView {
public:
    virtual ~SimulationView() {}
    virtual void afterStep() = 0;
    virtual void onFinish() = 0;
};

#endif
