#include "config.h"
#include <fstream>
#include <sstream>

static std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    size_t b = s.find_last_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    return s.substr(a, b - a + 1);
}

void Config::load(const std::string& path) {
    std::ifstream f(path);
    if (!f) return;

    std::string line;
    while (std::getline(f, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string k = trim(line.substr(0, eq));
        std::string v = trim(line.substr(eq + 1));

        std::stringstream ss(v);
        if      (k == "aimFov")           ss >> aimFov;
        else if (k == "aimSmooth")        ss >> aimSmooth;
        else if (k == "aimMaxStep")       ss >> aimMaxStep;
        else if (k == "aimKey")           ss >> aimKey;
        else if (k == "headshotOnly")     ss >> headshotOnly;
        else if (k == "humanize")         ss >> humanize;
        else if (k == "triggerEnabled")   ss >> triggerEnabled;
        else if (k == "triggerFov")       ss >> triggerFov;
        else if (k == "drawFov")          ss >> drawFov;
        else if (k == "drawSnapline")     ss >> drawSnapline;
        else if (k == "drawPanel")        ss >> drawPanel;
        else if (k == "boneHead")         ss >> std::hex >> boneHead >> std::dec;
        else if (k == "boneNeck")         ss >> std::hex >> boneNeck >> std::dec;
        else if (k == "offsetEntityList") ss >> std::hex >> offsetEntityList >> std::dec;
        else if (k == "offsetEntityCount")ss >> std::hex >> offsetEntityCount >> std::dec;
        else if (k == "offsetViewMatrix") ss >> std::hex >> offsetViewMatrix >> std::dec;
        else if (k == "offsetLocalPlayer")ss >> std::hex >> offsetLocalPlayer >> std::dec;
    }
}

void Config::save(const std::string& path) const {
    std::ofstream f(path);
    f << "# FF Aim config\n";
    f << "aimFov=" << aimFov << "\n";
    f << "aimSmooth=" << aimSmooth << "\n";
    f << "aimMaxStep=" << aimMaxStep << "\n";
    f << "aimKey=" << aimKey << "\n";
    f << "headshotOnly=" << headshotOnly << "\n";
    f << "humanize=" << humanize << "\n";
    f << "triggerEnabled=" << triggerEnabled << "\n";
    f << "triggerFov=" << triggerFov << "\n";
    f << "drawFov=" << drawFov << "\n";
    f << "drawSnapline=" << drawSnapline << "\n";
    f << "drawPanel=" << drawPanel << "\n";
    f << "boneHead=0x" << std::hex << boneHead << "\n";
    f << "boneNeck=0x" << std::hex << boneNeck << "\n";
    f << "offsetEntityList=0x"  << std::hex << offsetEntityList << "\n";
    f << "offsetEntityCount=0x" << std::hex << offsetEntityCount << "\n";
    f << "offsetViewMatrix=0x"  << std::hex << offsetViewMatrix << "\n";
    f << "offsetLocalPlayer=0x" << std::hex << offsetLocalPlayer << "\n";
}
