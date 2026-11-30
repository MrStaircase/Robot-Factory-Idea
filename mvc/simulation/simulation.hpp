#include <vector>

class Registry{};

enum class DataRequest{NONE, LOAD, SAVE};

class IData{
    public:
    virtual ~IData() = default;
    virtual bool load(Registry&) = 0;
    virtual void save(const Registry&) = 0;
};

class Event{};
class IDraw{
public:
    virtual ~IDraw() = default;
    virtual void draw(const Registry&) = 0;
    virtual std::vector<Event> get_events() = 0;
};

class SystemManager{};

enum class SimulationState{CONTINUE, QUIT, FAILURE};

class Simulation{
private:
    SystemManager& _system_manager;
    
public:
    Registry registry;
    DataRequest data_request = DataRequest::NONE;

    Simulation(SystemManager&);
    
    SimulationState init();
    SimulationState event(const Event&);
    SimulationState iterate();

    void quit();
};