#include <iostream>
#include <fstream>
#include <ctime>

struct Cable {
    int first;
    int second;
    int cost;
};

int main() {
    std::ifstream fin("graph.txt");
    if (!fin.is_open()) {
        std::cout << "err: не найден файл\n";
        return -1;
    }

    int bCount, cCount;
    fin >> bCount >> cCount;

    Cable* allCables = new Cable[cCount];
    for (int i = 0; i < cCount; i++) {
        fin >> allCables[i].first >> allCables[i].second >> allCables[i].cost;
    }

    fin.close();
    clock_t start = clock();

    for (int i = 0; i < cCount - 1; i++) {
        for (int j = 0; j < cCount - 1 - i; j++) {
            if (allCables[j].cost > allCables[j + 1].cost) {
                Cable temp = allCables[j];
                allCables[j] = allCables[j + 1];
                allCables[j + 1] = temp;
            }
        }
    }

    int* group = new int[bCount + 1];
    for (int i = 1; i <= bCount; i++) {
        group[i] = i;
    }

    Cable* selectedCables = new Cable[bCount - 1];
    int selectedCount = 0;
    int totalCost = 0;

    for (int i = 0; i < cCount; i++) {
        int first = allCables[i].first;
        int second = allCables[i].second;

        if (group[first] != group[second]) {
            selectedCables[selectedCount] = allCables[i];
            selectedCount++;
            totalCost += allCables[i].cost;

            int oldGroup = group[second];
            int newGroup = group[first];
            for (int k = 1; k <= bCount; k++) {
                if (group[k] == oldGroup) {
                    group[k] = newGroup;
                }
            }
        }
    }

    double timeMs = (double)(clock() - start) / CLOCKS_PER_SEC * 1000.0;

    if (selectedCount < bCount - 1) {
        std::cout << "err: невозможно соединить все здания\n";
    } else {
        std::cout << "выбранные соединения:\n";
        for (int i = 0; i < selectedCount; i++) {
            std::cout << selectedCables[i].first << " - " << selectedCables[i].second << " (стоимость: " << selectedCables[i].cost << ")\n";
        }
        std::cout << "итоговая минимальная стоимость: " << totalCost << "\n";
    }

    std::cout << "время: " << timeMs << " мс\n";
    delete[] allCables;
    delete[] group;
    delete[] selectedCables;

    return 0;
}
// сложность реализации O(cCount^2 + bCount^2):
// O(cCount^2) - сортировка пузырьком + O(bCount^2) - слияние зданий из каждой из bCount групп bCount-1 раз