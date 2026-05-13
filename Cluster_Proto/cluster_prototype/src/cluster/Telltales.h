#pragma once

#include <cluster_prototype/common.h>
#include <string>
#include <vector>

namespace cluster {

struct Telltale {
    std::string    name;
    TelltaleState  state;

    Telltale(const std::string& name, TelltaleState state = TelltaleState::Off);
    std::string stateStr() const;
};

class TelltaleManager {
public:
    TelltaleManager();

    void setState(const std::string& name, TelltaleState state);
    TelltaleState getState(const std::string& name) const;
    void printAll() const;

private:
    std::vector<Telltale> telltales_;
};

} // namespace cluster
