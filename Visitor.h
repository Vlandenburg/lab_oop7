#pragma once
#include "NPC.h"
#include <memory>
#include <random>

class Knight; class Druid; class Elf;

class Visitor {
public:
    virtual void visit(std::shared_ptr<Knight> attacker, std::shared_ptr<NPC> defender) = 0;
    virtual void visit(std::shared_ptr<Druid> attacker, std::shared_ptr<NPC> defender) = 0;
    virtual void visit(std::shared_ptr<Elf> attacker, std::shared_ptr<NPC> defender) = 0;
    virtual ~Visitor() = default;
};

inline void Knight::accept(std::shared_ptr<Visitor> v, std::shared_ptr<NPC> defender) { v->visit(std::static_pointer_cast<Knight>(shared_from_this()), defender); }
inline void Druid::accept(std::shared_ptr<Visitor> v, std::shared_ptr<NPC> defender) { v->visit(std::static_pointer_cast<Druid>(shared_from_this()), defender); }
inline void Elf::accept(std::shared_ptr<Visitor> v, std::shared_ptr<NPC> defender) { v->visit(std::static_pointer_cast<Elf>(shared_from_this()), defender); }

class BattleVisitor : public Visitor {
    bool dice_roll() {
        static std::mt19937 gen(std::random_device{}());
        std::uniform_int_distribution<> dis(1, 6);
        return dis(gen) > dis(gen);
    }
public:
    void visit(std::shared_ptr<Knight> attacker, std::shared_ptr<NPC> defender) override {
        if (defender->type == ELF && dice_roll()) {
            defender->kill();
            attacker->notify(attacker->name + " killed " + defender->name);
        }
    }
    void visit(std::shared_ptr<Druid> attacker, std::shared_ptr<NPC> defender) override {
        if (defender->type == DRUID && attacker.get() != defender.get() && dice_roll()) {
            defender->kill();
            attacker->notify(attacker->name + " killed " + defender->name);
        }
    }
    void visit(std::shared_ptr<Elf> attacker, std::shared_ptr<NPC> defender) override {
        if ((defender->type == KNIGHT || defender->type == DRUID) && dice_roll()) {
            defender->kill();
            attacker->notify(attacker->name + " killed " + defender->name);
        }
    }
};