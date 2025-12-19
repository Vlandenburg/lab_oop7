#pragma once
#include <string>
#include <memory>
#include <shared_mutex>
#include <algorithm>
#include "Observer.h"

struct Point { int x, y; };
enum NpcType { KNIGHT, DRUID, ELF };

class Visitor;

class NPC : public Subject, public std::enable_shared_from_this<NPC> {
public:
    NpcType type;
    std::string name;
    Point coords;
    bool alive = true;
    mutable std::shared_mutex mtx;

    NPC(NpcType t, const std::string& n, int x, int y) : type(t), name(n), coords{x, y} {}
    virtual ~NPC() = default;

    virtual int get_move_dist() = 0;
    virtual int get_kill_dist() = 0;
    
    // Атакующий (this) принимает визитора и атакует defender
    virtual void accept(std::shared_ptr<Visitor> v, std::shared_ptr<NPC> defender) = 0;

    bool isAlive() {
        std::shared_lock lock(mtx);
        return alive;
    }
    void kill() {
        std::unique_lock lock(mtx);
        alive = false;
    }
    void move(int dx, int dy, int max_x, int max_y) {
        std::unique_lock lock(mtx);
        if (!alive) return;
        coords.x = std::max(0, std::min(max_x, coords.x + dx));
        coords.y = std::max(0, std::min(max_y, coords.y + dy));
    }
};

class Knight : public NPC {
public:
    using NPC::NPC;
    int get_move_dist() override { return 30; }
    int get_kill_dist() override { return 10; }
    void accept(std::shared_ptr<Visitor> v, std::shared_ptr<NPC> defender) override;
};

class Druid : public NPC {
public:
    using NPC::NPC;
    int get_move_dist() override { return 10; }
    int get_kill_dist() override { return 10; }
    void accept(std::shared_ptr<Visitor> v, std::shared_ptr<NPC> defender) override;
};

class Elf : public NPC {
public:
    using NPC::NPC;
    int get_move_dist() override { return 10; }
    int get_kill_dist() override { return 50; }
    void accept(std::shared_ptr<Visitor> v, std::shared_ptr<NPC> defender) override;
};