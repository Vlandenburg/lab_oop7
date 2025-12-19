#pragma once
#include "NPC.h"

class Factory {
public:
    static std::shared_ptr<NPC> create(const std::string& type, const std::string& name, int x, int y) {
        if (type == "Knight") return std::make_shared<Knight>(KNIGHT, name, x, y);
        if (type == "Druid") return std::make_shared<Druid>(DRUID, name, x, y);
        if (type == "Elf") return std::make_shared<Elf>(ELF, name, x, y);
        return nullptr;
    }
};