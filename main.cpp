#include "pvz.h"

#include <iostream>
#include <limits>
#include <string>
using namespace std;

void displayMenu() {
    cout << "\n=== PVZ LANE DEFENSE ===" << endl;
    cout << "1. Tanam plant" << endl;
    cout << "2. Hapus plant" << endl;
    cout << "3. Lihat board dan graph" << endl;
    cout << "4. Mulai wave berikutnya" << endl;
    cout << "5. Jalankan satu giliran" << endl;
    cout << "6. Lihat status" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilih menu: ";
}

bool readInteger(const string& prompt, int& value) {
    if (!prompt.empty()) {
        cout << prompt;
    }
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[Gagal] Input harus berupa bilangan bulat. Aksi dibatalkan." << endl;
        return false;
    }
    return true;
}

int main() {
    GameManager game;
    initGame(game);

    displayBoard(game);

    int choice = -1;
    while (choice != 0) {
        if (game.state.gameover) {
            break;
        }

        displayMenu();
        if (!readInteger("", choice)) {
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: {
                int lane = 0, column = 0, typeChoice = 0;
                if (!readInteger("Masukkan lane (1-3): ", lane)) break;
                if (!readInteger("Masukkan petak (2-5): ", column)) break;
                if (!readInteger("Pilih jenis plant (1. Peashooter, 2. Repeater): ", typeChoice)) break;

                if (typeChoice == 1) {
                    plantAt(game, lane, column, PlantType::Peashooter);
                } else if (typeChoice == 2) {
                    plantAt(game, lane, column, PlantType::Repeater);
                } else {
                    cout << "[Gagal] Jenis plant tidak valid." << endl;
                }
                break;
            }
            case 2: {
                int lane = 0, column = 0;
                if (!readInteger("Masukkan lane (1-3): ", lane)) break;
                if (!readInteger("Masukkan petak (2-5): ", column)) break;

                removePlantAt(game, lane, column);
                break;
            }
            case 3: {
                displayBoard(game);
                displayGraph(game.board);
                break;
            }
            case 4: {
                createWave(game, game.state.currentWave + 1);
                break;
            }
            case 5: {
                executeTurn(game);
                break;
            }
            case 6: {
                displayStatus(game);
                break;
            }
            case 0: {
                cout << "Keluar dari program." << endl;
                break;
            }
            default: {
                cout << "[Gagal] Pilihan menu tidak valid." << endl;
                break;
            }
        }
    }

    clearQueue(game.waveQueue);
    clearGraph(game.board);
    return 0;
}
