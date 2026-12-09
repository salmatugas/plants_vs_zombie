#include "pvz.h"

#include <iostream>
using namespace std;

void initGame(GameManager& game) {
    createGraph(game.board);
    createQueue(game.waveQueue);
    game.activeZombieCount = 0;
    game.plantIdCounter = 1;
    game.zombieIdCounter = 1;

    game.state.currentWave = 0;
    game.state.maxWaves = 3;
    game.state.houseHp = 3;
    game.state.waveActive = false;
    game.state.gameover = false;
    game.state.victory = false;

    // 15 node petak 
    for (int lane = 1; lane <= NUM_LANES; lane++) {
        for (int column = 1; column <= CELLS_PER_LANE; column++) {
            Cell cell{};
            cell.id = cellId(lane, column);
            cell.lane = lane;
            cell.position = column;
            addNode(game.board, cell);
        }
    }

    // 1 node House bersama 
    Cell house{};
    house.id = HOUSE_NODE_ID;
    house.isHouse = true;
    addNode(game.board, house);

    for (int lane = 1; lane <= NUM_LANES; lane++) {
        for (int column = 1; column <= CELLS_PER_LANE; column++) {
            NodeId from = cellId(lane, column);

            // edge Movement : petak berikutnya, atau rumah pada petak terakhir
            NodeId movementTarget =
                column == CELLS_PER_LANE ? HOUSE_NODE_ID
                                         : cellId(lane, column + 1);
            addEdge(game.board, from, movementTarget, EdgeType::Movement);

            // edge AttackRange : petak-petak menuju sisi spawn pada lane yang sama (zombie datang dari sana), maksimal empat petak
            for (int range = 1; range <= 4 && column - range >= 1; range++) {
                addEdge(game.board, from, cellId(lane, column - range),
                        EdgeType::AttackRange);
            }
        }
    }
}

void displayBoard(const GameManager& game) {
    cout << "\n================ BOARD PERMAINAN ================" << endl;
    cout << "Lane 1-3 | Petak 1-" << CELLS_PER_LANE
         << " | H=Rumah, P(hp)=Plant, Z(jumlah)=Zombie" << endl;

    for (int lane = 1; lane <= NUM_LANES; lane++) {
        cout << "Lane " << lane << ": ";

        for (int column = 1; column <= CELLS_PER_LANE; column++) {
            NodeId id = cellId(lane, column);
            const GraphNode* node = findNode(game.board, id);
            int zombieCount = 0;

            // hitung zombie aktif pada petak ini 
            for (int index = 0; index < game.activeZombieCount; index++) {
                if (game.activeZombies[index].active &&
                    game.activeZombies[index].currentCell == id) {
                    zombieCount++;
                }
            }

            if (node != Nil && node->info.hasPlant && zombieCount > 0) {
                cout << "[" << id << ":P(" << node->info.plant.hp << ")+Z("
                     << zombieCount << ")] ";
            } else if (node != Nil && node->info.hasPlant) {
                cout << "[" << id << ":P(" << node->info.plant.hp << ")] ";
            } else if (zombieCount > 0) {
                cout << "[" << id << ":Z(" << zombieCount << ")] ";
            } else {
                cout << "[" << id << ": ] ";
            }
        }

        cout << "[H]" << endl;
    }

    cout << "==================================================" << endl;
}

void displayStatus(const GameManager& game) {
    cout << "\n--- STATUS PERMAINAN ---" << endl;
    cout << "HP Rumah        : " << game.state.houseHp << endl;
    cout << "Wave            : " << game.state.currentWave
         << " / " << game.state.maxWaves << endl;
    cout << "Zombie menunggu : " << size(game.waveQueue) << endl;
    cout << "Zombie aktif    : " << game.activeZombieCount << endl;
}

bool createWave(GameManager& game, int waveNumber) {
    // wave hanya boleh dimulai berurutan, saat tidak ada wave/zombie tersisa 
    if (game.state.gameover || game.state.waveActive ||
        !isEmpty(game.waveQueue) || game.activeZombieCount != 0 ||
        waveNumber != game.state.currentWave + 1 ||
        waveNumber < 1 || waveNumber > game.state.maxWaves) {
        cout << "[Gagal] Wave tidak dapat dimulai sekarang." << endl;
        return false;
    }

    // jenis zombie tiap wave : [wave][urutan zombie] 
    static const ZombieType waveTypes[3][3] = {
        {ZombieType::Normal, ZombieType::Normal, ZombieType::Normal},
        {ZombieType::Normal, ZombieType::Normal, ZombieType::Tank},
        {ZombieType::Normal, ZombieType::Tank, ZombieType::Tank},
    };
    Wave wave{};
    wave.number = waveNumber;
    wave.zombieCount = 3;
    for (int index = 0; index < wave.zombieCount; index++) {
        wave.zombieTypes[index] = waveTypes[waveNumber - 1][index];
        wave.lanes[index] = index + 1;   // zombie ke-i muncul di lane i 
    }

    for (int index = 0; index < wave.zombieCount; index++) {
        enqueue(game.waveQueue,
                createZombieData(game.zombieIdCounter++, wave.zombieTypes[index],
                                 wave.lanes[index]));
    }

    game.state.currentWave = waveNumber;
    game.state.waveActive = true;

    cout << "\n>>> MEMULAI WAVE " << waveNumber << " <<<" << endl;

    cout << size(game.waveQueue) << " zombie masuk ke Queue." << endl;
    return true;
}

bool plantAt(GameManager& game, int lane, int column, PlantType plantType) {
    const NodeId id = cellId(lane, column);
    adrNode node = id == -1 ? Nil : findNode(game.board, id);

    if (node == Nil || node->info.isHouse) {
        cout << "[Gagal] Lane atau petak tidak valid." << endl;
        return false;
    }
    // petak 1 adalah tempat spawn zombie, plant hanya boleh di petak 2-5 
    if (column == 1) {
        cout << "[Gagal] Petak 1 adalah tempat spawn zombie. "
                "Plant hanya boleh ditanam di petak 2-5." << endl;
        return false;
    }
    if (node->info.hasPlant) {
        cout << "[Gagal] Petak sudah ditempati plant." << endl;
        return false;
    }
    if (plantType != PlantType::Peashooter && plantType != PlantType::Repeater) {
        cout << "[Gagal] Jenis plant tidak valid." << endl;
        return false;
    }

    Plant plant = createPlantData(
        game.plantIdCounter, plantType, lane, id);
    if (plant.id == -1) {
        cout << "[Gagal] Jenis plant tidak valid." << endl;
        return false;
    }
    game.plantIdCounter++;
    node->info.plant = plant;
    node->info.hasPlant = true;

    cout << "[Berhasil] " << node->info.plant.name
         << " ditanam di lane " << lane << ", petak " << column << "." << endl;
    return true;
}

bool removePlantAt(GameManager& game, int lane, int column) {
    const NodeId id = cellId(lane, column);
    adrNode node = id == -1 ? Nil : findNode(game.board, id);

    if (node == Nil || node->info.isHouse) {
        cout << "[Gagal] Lane atau petak tidak valid." << endl;
        return false;
    }
    if (!node->info.hasPlant) {
        cout << "[Gagal] Tidak ada plant pada petak tersebut." << endl;
        return false;
    }

    cout << "[Berhasil] " << node->info.plant.name
         << " dihapus dari lane " << lane << ", petak " << column << "." << endl;
    node->info.hasPlant = false;
    node->info.plant = Plant{};
    return true;
}

void spawnZombieFromQueue(GameManager& game) {
    if (isEmpty(game.waveQueue) ||
        game.activeZombieCount >= MAX_ACTIVE_ZOMBIES) {
        return;
    }

    // pindahkan zombie dari queue ke petak pertama lanenya 
    Zombie zombie = dequeue(game.waveQueue);
    zombie.currentCell = cellId(zombie.lane, 1);
    zombie.active = true;
    game.activeZombies[game.activeZombieCount++] = zombie;

    cout << "[Spawn] " << zombie.name << " muncul di Lane "
         << zombie.lane << "." << endl;
}

void zombieAttackPlant(Zombie& zombie, adrNode plantNode) {
    Plant& plant = plantNode->info.plant;
    int hpBefore = plant.hp;
    plant.hp -= zombie.damage;
    if (plant.hp < 0) {
        plant.hp = 0;
    }

    cout << "[Serangan Zombie] " << zombie.name
         << " menyerang " << plant.name << ". HP plant: "
         << hpBefore << " -> " << plant.hp << endl;

    // plant hancur : hapus dari petak sehingga zombie dapat lanjut bergerak 
    if (plant.hp == 0) {
        cout << "[Plant Hancur] " << plant.name << " di lane "
             << plantNode->info.lane << ", petak "
             << plantNode->info.position << " dihancurkan." << endl;
        plantNode->info.hasPlant = false;
        plantNode->info.plant = Plant{};
    }
}

void advanceZombies(GameManager& game) {
    for (int index = 0; index < game.activeZombieCount; index++) {
        Zombie& zombie = game.activeZombies[index];
        if (!zombie.active) {
            continue;
        }

        // zombie hanya bergerak mengikuti edge Movement 
        NodeId nextId = -1;
        if (!getMovementNeighbor(game.board, zombie.currentCell, nextId)) {
            continue;
        }

        adrNode next = findNode(game.board, nextId);
        if (next == Nil) {
            continue;
        }

        // petak tujuan berisi plant : zombie berhenti dan menyerang plant 
        if (!next->info.isHouse && next->info.hasPlant) {
            zombieAttackPlant(zombie, next);
            continue;
        }

        zombie.currentCell = nextId;

        // mencapai House : HP House berkurang, zombie dikeluarkan dari board 
        if (next->info.isHouse) {
            game.state.houseHp--;
            if (game.state.houseHp < 0) {
                game.state.houseHp = 0;
            }

            cout << "[Bahaya] " << zombie.name
                 << " mencapai rumah. HP rumah tersisa: "
                 << game.state.houseHp << endl;
            zombie.active = false;
        }
    }
}

void plantsAttack(GameManager& game) {
    for (int lane = 1; lane <= NUM_LANES; lane++) {
        for (int column = 1; column <= CELLS_PER_LANE; column++) {
            const NodeId plantCellId = cellId(lane, column);
            adrNode plantNode = findNode(game.board, plantCellId);
            if (plantNode == Nil || !plantNode->info.hasPlant) {
                continue;
            }

            Plant& plant = plantNode->info.plant;

            // cari zombie valid terdekat : lane sama, di sisi spawn plant (petak lebih kecil), dalam jangkauan, dan terhubung edge AttackRange 
            int targetIndex = -1;
            int nearestDistance = CELLS_PER_LANE + 1;

            for (int index = 0; index < game.activeZombieCount; index++) {
                Zombie& zombie = game.activeZombies[index];
                if (!zombie.active || zombie.lane != plant.lane) {
                    continue;
                }

                const GraphNode* zombieNode =
                    findNode(game.board, zombie.currentCell);
                if (zombieNode == Nil || zombieNode->info.isHouse) {
                    continue;
                }

                const int distance =
                    plantNode->info.position - zombieNode->info.position;
                if (distance > 0 && distance <= plant.range &&
                    hasAttackRangeEdge(game.board, plantCellId,
                                       zombie.currentCell) &&
                    distance < nearestDistance) {
                    nearestDistance = distance;
                    targetIndex = index;
                }
            }

            // serang target : kurangi HP, tandai tidak aktif jika HP habis 
            if (targetIndex != -1) {
                Zombie& target = game.activeZombies[targetIndex];
                int hpBefore = target.hp;
                target.hp -= plant.damage;
                if (target.hp < 0) {
                    target.hp = 0;
                }

                cout << "[Serangan Plant] " << plant.name
                     << " menyerang " << target.name << ". HP zombie: "
                     << hpBefore << " -> " << target.hp << endl;

                if (target.hp == 0) {
                    target.active = false;
                }
            }
        }
    }
}

void removeDefeatedZombies(GameManager& game) {
    int index = 0;
    while (index < game.activeZombieCount) {
        if (!game.activeZombies[index].active ||
            game.activeZombies[index].hp <= 0) {
            // geser elemen sesudahnya ke kiri untuk menutup celah 
            for (int next = index; next < game.activeZombieCount - 1; next++) {
                game.activeZombies[next] = game.activeZombies[next + 1];
            }
            game.activeZombies[game.activeZombieCount - 1] = Zombie{};
            game.activeZombieCount--;
        } else {
            index++;
        }
    }
}

void checkGameStatus(GameManager& game) {
    // kalah diprioritaskan jika kedua kondisi terjadi bersamaan 
    if (game.state.houseHp <= 0) {
        game.state.houseHp = 0;
        game.state.gameover = true;
        game.state.victory = false;
        game.state.waveActive = false;
        cout << "\nGAME OVER! Rumah telah hancur." << endl;
        return;
    }

    // wave selesai : queue kosong dan tidak ada zombie aktif 
    if (game.state.waveActive && isEmpty(game.waveQueue) &&
        game.activeZombieCount == 0) {
        game.state.waveActive = false;
        cout << "\nWave " << game.state.currentWave
             << " berhasil diselesaikan." << endl;

        if (game.state.currentWave == game.state.maxWaves) {
            game.state.gameover = true;
            game.state.victory = true;
            cout << "Selamat, semua wave berhasil ditahan!" << endl;
        }
    }
}

void executeTurn(GameManager& game) {
    if (!game.state.waveActive || game.state.gameover) {
        cout << "[Info] Tidak ada wave yang sedang berjalan." << endl;
        return;
    }

    cout << "\n=== GILIRAN ===" << endl;
    spawnZombieFromQueue(game);
    plantsAttack(game);
    removeDefeatedZombies(game);
    if (game.state.houseHp > 0) {
        advanceZombies(game);
        removeDefeatedZombies(game);
    }
    displayBoard(game);
    checkGameStatus(game);
}
