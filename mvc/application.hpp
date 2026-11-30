
class Registry{};
class IData{
    public:
    virtual ~IData() = default;
    virtual bool load(Registry&) = 0;
    virtual void save(const Registry&) = 0;
};

class Event{};
#include <vector>
class IDraw{
public:
    virtual ~IDraw() = default;
    virtual void draw(const Registry&) = 0;
    virtual std::vector<Event> get_events() = 0;
};

class JsonManager{};
class SdlDrawManager{};
class SystemManager{};

class JsonData: public IData{
private:
    JsonManager& _manager;
public:
    JsonData(JsonManager& manager): _manager(manager) {}
    bool load(Registry&) override { return false; }
    void save(const Registry&) override {}
};
class SdlDraw: public IDraw{
private:
    SdlDrawManager& _manager;
public:
    SdlDraw(SdlDrawManager& manager): _manager(manager) {}
    void draw(const Registry&) override {}
    std::vector<Event> get_events() override { return {}; }
};

enum class SimulationState{CONTINUE, QUIT, FAILURE};

enum class DataRequest{NONE, LOAD, SAVE};

class Simulation{
private:
    SystemManager& _system_manager;
    
public:
    Registry registry;
    DataRequest data_request = DataRequest::NONE;

    Simulation(SystemManager& system_manager):
        _system_manager(system_manager) {}
    
    SimulationState init() { return SimulationState::CONTINUE; }
    SimulationState event(const Event&) { return SimulationState::CONTINUE; }
    SimulationState iterate() { return SimulationState::CONTINUE; }
    void quit() {}
};

class Application{
private:
    IData& _data;
    IDraw& _draw;
    Simulation& _simulation;

public:
    Application(IData&, IDraw&, Simulation&);
    void run();
};