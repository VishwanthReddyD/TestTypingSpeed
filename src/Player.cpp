#include "Player.hpp"

Player::Player() : name("Player"), score(0), speed(0) {}

std::string Player::getName() const {
    return name;
}

void Player::setName(const std::string& name) {
    this->name = name;
}

void Player::updateScore(int points) {
    score += points;
}

void Player::setSpeed(int speed) {
    this->speed = speed;
}

int Player::getScore() const {
    return score;
}

int Player::getSpeed() const {
    return speed;
}