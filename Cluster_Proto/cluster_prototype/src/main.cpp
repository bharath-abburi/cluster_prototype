#include <iostream>
#include <cstdlib>
#include <ctime>
#include "cluster/InstrumentCluster.h"

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::cout << "=== Automotive Instrument Cluster Prototype ===\n\n";

    cluster::InstrumentCluster ic;
    ic.init();

    // Run 5 simulation cycles
    for (int cycle = 1; cycle <= 5; ++cycle) {
        std::cout << "--- Cycle " << cycle << " ---\n";
        std::cout << "Simulating CAN messages...\n";
        ic.update();
        ic.render();
    }

    std::cout << "Simulation complete.\n";
    return 0;
}
