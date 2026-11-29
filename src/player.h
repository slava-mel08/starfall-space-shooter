
#include "Player.h"

#include <algorithm>

namespace {
    constexpr float kScreenWidth = 800.0f;
    constexpr float kScreenHeight = 600.0f;

    constexpr float kPlayerWidth = 40.0f;
    constexpr float kPlayerHeight = 30.0f;
    constexpr float kPlayerSpeed = 300.0f;
    constexpr float kEngineSpeed = 450.0f;

    constexpr float kBulletSpeed = 500.0f;
    constexpr float kBulletWidth = 6.0f;
    constexpr float kBulletHeight = 12.0f;

    constexpr float kShootDelay = 0.25f;
    constexpr float kWeaponShootDelay = 0.12f;

    constexpr float kMaxEnergy = 100.0f;
    constexpr float kEnergyDrain = 25.0f;
    constexpr float kEnergyRegen = 15.0f;
}

Player::Player()
    : lives(3),
    energy(kMaxEnergy),
    position{ kScreenWidth / 2.0f, kScreenHeight - 60.0f },
    shoot_cooldown(0.0f),
    current_upgrade(Upgrade::kNone) {
}

void Player::Update(float dt) {
    if (IsKeyPressed(KEY_ONE)) {
        current_upgrade = current_upgrade == Upgrade::kEngine
            ? Upgrade::kNone
            : Upgrade::kEngine;
    }

    if (IsKeyPressed(KEY_TWO)) {
        current_upgrade = current_upgrade == Upgrade::kWeapon
            ? Upgrade::kNone
            : Upgrade::kWeapon;
    }

    if (IsKeyPressed(KEY_THREE)) {
        current_upgrade = current_upgrade == Upgrade::kShield
            ? Upgrade::kNone
            : Upgrade::kShield;
    }

    if (current_upgrade != Upgrade::kNone && energy > 0.0f) {
        energy -= kEnergyDrain * dt;

        if (energy <= 0.0f) {
            energy = 0.0f;
            current_upgrade = Upgrade::kNone;
        }
    }
    else {
        energy += kEnergyRegen * dt;

        if (energy > kMaxEnergy) {
            energy = kMaxEnergy;
        }
    }

    Vector2 movement = { 0.0f, 0.0f };

    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        movement.x += 1.0f;
    }

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        movement.x -= 1.0f;
    }

    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
        movement.y -= 1.0f;
    }

    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
        movement.y += 1.0f;
    }

    if (movement.x != 0.0f || movement.y != 0.0f) {
        movement = Vector2Normalize(movement);
    }

    float movement_speed = kPlayerSpeed;

    if (current_upgrade == Upgrade::kEngine) {
        movement_speed = kEngineSpeed;
    }

    position.x += movement.x * movement_speed * dt;
    position.y += movement.y * movement_speed * dt;

    if (position.x < kPlayerWidth / 2.0f) {
        position.x = kPlayerWidth / 2.0f;
    }

    if (position.x > kScreenWidth - kPlayerWidth / 2.0f) {
        position.x = kScreenWidth - kPlayerWidth / 2.0f;
    }

    if (position.y < kPlayerHeight / 2.0f) {
        position.y = kPlayerHeight / 2.0f;
    }

    if (position.y > kScreenHeight - kPlayerHeight / 2.0f) {
        position.y = kScreenHeight - kPlayerHeight / 2.0f;
    }

    if (shoot_cooldown > 0.0f) {
        shoot_cooldown -= dt;
    }

    if (IsKeyDown(KEY_SPACE) && shoot_cooldown <= 0.0f) {
        Bullet bullet;

        bullet.pos = {
            position.x,
            position.y - kPlayerHeight / 2.0f
        };

        bullet.vel = { 0.0f, -kBulletSpeed };
        bullet.active = true;

        bullets.push_back(bullet);

        shoot_cooldown = current_upgrade == Upgrade::kWeapon
            ? kWeaponShootDelay
            : kShootDelay;
    }

    for (Bullet& bullet : bullets) {
        if (!bullet.active) {
            continue;
        }

        bullet.pos.x += bullet.vel.x * dt;
        bullet.pos.y += bullet.vel.y * dt;

        if (bullet.pos.y + kBulletHeight < 0.0f) {
            bullet.active = false;
        }
    }

    bullets.erase(
        std::remove_if(
            bullets.begin(),
            bullets.end(),
            [](const Bullet& bullet) {
                return !bullet.active;
            }
        ),
        bullets.end()
    );
}

void Player::Draw() const {
    Vector2 top = {
        position.x,
        position.y - kPlayerHeight / 2.0f
    };

    Vector2 left = {
        position.x - kPlayerWidth / 2.0f,
        position.y + kPlayerHeight / 2.0f
    };

    Vector2 right = {
        position.x + kPlayerWidth / 2.0f,
        position.y + kPlayerHeight / 2.0f
    };

    DrawTriangle(top, left, right, SKYBLUE);

    if (current_upgrade == Upgrade::kShield) {
        DrawCircleLines(
            static_cast<int>(position.x),
            static_cast<int>(position.y),
            35.0f,
            BLUE
        );
    }

    for (const Bullet& bullet : bullets) {
        DrawRectangle(
            static_cast<int>(bullet.pos.x - kBulletWidth / 2.0f),
            static_cast<int>(bullet.pos.y - kBulletHeight / 2.0f),
            static_cast<int>(kBulletWidth),
            static_cast<int>(kBulletHeight),
            YELLOW
        );
    }
}

Rectangle Player::GetBounds() const {
    return {
        position.x - kPlayerWidth / 2.0f,
        position.y - kPlayerHeight / 2.0f,
        kPlayerWidth,
        kPlayerHeight
    };
}

std::vector<Bullet>& Player::GetBullets() {
    return bullets;
}

void Player::Reset() {
    position = {
        kScreenWidth / 2.0f,
        kScreenHeight - 60.0f
    };

    lives = 3;
    energy = kMaxEnergy;
    shoot_cooldown = 0.0f;
    current_upgrade = Upgrade::kNone;

    bullets.clear();
}

Rectangle Bullet::GetBounds() const {
    return {
        pos.x - kBulletWidth / 2.0f,
        pos.y - kBulletHeight / 2.0f,
        kBulletWidth,
        kBulletHeight
    };
}
