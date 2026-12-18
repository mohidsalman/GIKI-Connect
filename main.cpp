// main.cpp - Linkup entry point.
// Loads the data files, runs the menus, and saves on exit.
#include <iostream>
#include "src/SocialNetwork.h"
#include "src/App.h"

int main(int argc, char* argv[]) {
    std::string dataDir = (argc > 1) ? argv[1] : "data";   // optional: linkup <data folder>

    SocialNetwork net(dataDir);
    std::string report;
    if (net.load(report)) {
        std::cout << report << "\n";
    } else {
        std::cout << report << " Creating demo data (all demo passwords: pass123).\n";
        net.seedDemoData();
        std::string err;
        if (!net.save(err)) std::cout << "WARNING: " << err << "\n";
    }
    std::cout << "Admin login: " << SocialNetwork::ADMIN_USERNAME << " / "
              << SocialNetwork::ADMIN_PASSWORD << "\n";

    App app(net);
    app.run();
    return 0;
}
