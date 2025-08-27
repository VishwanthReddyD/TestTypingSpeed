#include "ScoreManager.hpp"
#include <iostream>
#include <fstream>

ScoreManager::ScoreManager() {}

void ScoreManager::saveScore(Player* player, int level) {
    scores.push_back({player->getName(), player->getScore(), player->getSpeed(), level});
    // Append to file like the C version
    std::ofstream out("file.txt", std::ios::app);
    if (out) {
        out << "\nname=" << player->getName()
            << "   score=" << player->getScore()
            << "    speed=" << player->getSpeed()
            << "    level=" << level;
    }
}

void ScoreManager::displayScorecard() {
    std::cout << "Scorecard (in-memory):\n";
    std::cout << "Name\tScore\tSpeed\tLevel\n";
    for (const Score& s : scores) {
        std::cout << s.name << "\t" << s.score << "\t" << s.speed << "\t" << s.level << "\n";
    }
    std::cout << "\nContents of file.txt:\n";
    std::ifstream in("file.txt");
    if (in) {
        std::cout << in.rdbuf();
    }
}