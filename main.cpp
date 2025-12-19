#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <chrono>
#include <queue>
#include <condition_variable>
#include <random>
#include <cmath>
#include "NPC.h"
#include "Visitor.h"
#include "Factory.h"

using namespace std::chrono_literals;

std::vector<std::shared_ptr<NPC>> npcs;
std::shared_mutex npcs_mutex;
std::queue<std::pair<std::shared_ptr<NPC>, std::shared_ptr<NPC>>> battle_queue;
std::mutex queue_mutex;
std::condition_variable cv;
bool game_active = true;

void battle_thread_func(std::shared_ptr<BattleVisitor> visitor) {
    while (game_active || !battle_queue.empty()) {
        std::unique_lock lock(queue_mutex);
        cv.wait_for(lock, 100ms, [] { return !battle_queue.empty(); });
        if (!battle_queue.empty()) {
            auto [att, def] = battle_queue.front();
            battle_queue.pop();
            lock.unlock();
            if (att->isAlive() && def->isAlive()) att->accept(visitor, def);
        }
    }
}

void move_thread_func() {
    std::mt19937 gen(std::random_device{}());
    while (game_active) {
        {
            std::shared_lock lock(npcs_mutex);
            for (auto& npc : npcs) {
                if (npc->isAlive()) {
                    std::uniform_int_distribution<> dis(-npc->get_move_dist(), npc->get_move_dist());
                    npc->move(dis(gen), dis(gen), 100, 100);
                }
            }
            for (auto& att : npcs) {
                for (auto& def : npcs) {
                    if (att != def && att->isAlive() && def->isAlive()) {
                        float d = std::sqrt(std::pow(att->coords.x - def->coords.x, 2) + std::pow(att->coords.y - def->coords.y, 2));
                        if (d <= att->get_kill_dist()) {
                            std::lock_guard q_lock(queue_mutex);
                            battle_queue.push({att, def});
                            cv.notify_one();
                        }
                    }
                }
            }
        }
        std::this_thread::sleep_for(50ms);
    }
}

int main() {
    ConsoleLogger cl; FileLogger fl;
    auto visitor = std::make_shared<BattleVisitor>();
    std::mt19937 gen(std::random_device{}());
    std::vector<std::string> types = {"Knight", "Druid", "Elf"};

    for (int i = 0; i < 50; ++i) {
        auto n = Factory::create(types[gen() % 3], "NPC_" + std::to_string(i), gen() % 100, gen() % 100);
        if (n) { n->attach(&cl); n->attach(&fl); npcs.push_back(n); }
    }

    std::thread move_thread(move_thread_func);
    std::thread battle_thread(battle_thread_func, visitor);

    auto start = std::chrono::steady_clock::now();
    while (std::chrono::steady_clock::now() - start < 30s) {
        {
            std::lock_guard lock(cout_mutex);
            std::cout << "\n--- MAP ---\n";
            std::shared_lock n_lock(npcs_mutex);
            int count = 0;
            for (auto& n : npcs) if (n->isAlive()) {
                std::cout << (n->type == KNIGHT ? "K" : n->type == DRUID ? "D" : "E") << "(" << n->coords.x << "," << n->coords.y << ") ";
                if (++count % 5 == 0) std::cout << "\n";
            }
            std::cout << "\n-----------\n";
        }
        std::this_thread::sleep_for(1s);
    }

    game_active = false;
    cv.notify_all();
    if (move_thread.joinable()) move_thread.join();
    if (battle_thread.joinable()) battle_thread.join();

    std::cout << "\nSURVIVORS:\n";
    for (auto& n : npcs) if (n->isAlive()) std::cout << n->name << " ";
    return 0;
}