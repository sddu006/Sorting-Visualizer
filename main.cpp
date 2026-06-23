#include <SDL2/SDL.h>
#include <iostream>
#include <random>
#include <algorithm>
#include <string>
#include <stack>
#include <vector>
#include <utility>

#undef main
class SortingAlgorithm {
public:
    int* arr;        // pointer to the array we're sorting
    int n;           // size of array
    bool done;       // is sorting complete?

    SortingAlgorithm(int* array, int size) {
        arr  = array;
        n    = size;
        done = false;
    }

    virtual void step() = 0;      // pure virtual — every child MUST implement this
    virtual int getJ() { return -1; }  // which index is being compared (for highlight)

    bool isDone() { return done; }

    virtual ~SortingAlgorithm() {}
};


class BubbleSort : public SortingAlgorithm {
public:
    int i, j;

    BubbleSort(int* array, int size) : SortingAlgorithm(array, size) {
        i = 0;
        j = 0;
    }

    void step() override {
        if (i < n - 1) {
            if (j < n - 1 - i) {
                if (arr[j] > arr[j + 1]) {
                    std::swap(arr[j], arr[j + 1]);
                }
                j++;
            } else {
                j = 0;
                i++;
            }
        } else {
            done = true;
        }
    }

    int getJ() override { return j; }
};


class SelectionSort : public SortingAlgorithm {
public:
    int i, j, minIdx;

    SelectionSort(int* array, int size) : SortingAlgorithm(array, size) {
        i      = 0;
        j      = 1;
        minIdx = 0;
    }

    void step() override {
        if (i < n - 1) {
            if (j < n) {
                // Is arr[j] smaller than current minimum?
                if (arr[j] < arr[minIdx]) {
                    minIdx = j;
                }
                j++;
            } else {
                // Found minimum of unsorted part — swap to front
                std::swap(arr[i], arr[minIdx]);
                i++;
                j      = i + 1;
                minIdx = i;
            }
        } else {
            done = true;
        }
    }

    int getJ() override { return j; }
};


class InsertionSort : public SortingAlgorithm {
public:
    int i, j;
    int key;

    InsertionSort(int* array, int size) : SortingAlgorithm(array, size) {
        i   = 1;
        j   = 0;
        key = array[1];
    }

    void step() override {
        if (i < n) {
            if (j >= 0 && arr[j] > key) {
                // Shift element one position to the right
                arr[j + 1] = arr[j];
                j--;
            } else {
                // Found correct position — insert key here
                arr[j + 1] = key;
                i++;
                if (i < n) {
                    key = arr[i];
                    j   = i - 1;
                }
            }
        } else {
            done = true;
        }
    }

    int getJ() override { return j; }
};

class MergeSort : public SortingAlgorithm {
public:
    std::vector<int> temp;
    int currentJ;

    struct MergeOp {
        int left, mid, right;
        int i, j, k;
    };

    std::stack<MergeOp> mergeStack;

    MergeSort(int* array, int size) : SortingAlgorithm(array, size), temp(size) {
        currentJ = 0;

        // Temporary stack to collect ops
        std::stack<MergeOp> tempStack;

        // Push merge operations bottom-up
        for (int width = 1; width < n; width *= 2) {
            for (int lo = 0; lo < n - width; lo += 2 * width) {
                int mid = lo + width - 1;
                int hi  = std::min(lo + 2 * width - 1, n - 1);
                MergeOp op;
                op.left = lo;
                op.mid  = mid;
                op.right = hi;
                op.i    = lo;
                op.j    = mid + 1;
                op.k    = lo;
                tempStack.push(op);
            }
        }

        // Reverse so smallest merges happen first
        while (!tempStack.empty()) {
            mergeStack.push(tempStack.top());
            tempStack.pop();
        }
    }

    void step() override {
        if (mergeStack.empty()) {
            done = true;
            return;
        }

        MergeOp& op = mergeStack.top();

        if (op.i <= op.mid && op.j <= op.right) {
            if (arr[op.i] <= arr[op.j]) {
                temp[op.k++] = arr[op.i++];
            } else {
                temp[op.k++] = arr[op.j++];
            }
        } else {
            while (op.i <= op.mid)  temp[op.k++] = arr[op.i++];
            while (op.j <= op.right) temp[op.k++] = arr[op.j++];
            for (int x = op.left; x <= op.right; x++) arr[x] = temp[x];
            currentJ = op.left;
            mergeStack.pop();
        }
    }

    int getJ() override { return currentJ; }
};
class QuickSort : public SortingAlgorithm {
public:
    std::stack<std::pair<int,int>> stk;
    int low, high, pivot, i, j;
    bool partitioning;
    int currentJ;

    QuickSort(int* array, int size) : SortingAlgorithm(array, size) {
        currentJ     = 0;
        partitioning = false;
        stk.push({0, n - 1});
        setupPartition();
    }

    void setupPartition() {
        if (!stk.empty()) {
            auto [l, h] = stk.top();
            stk.pop();
            low          = l;
            high         = h;
            pivot        = arr[high];  // pick last element as pivot
            i            = low - 1;
            j            = low;
            partitioning = true;
        }
    }

    void step() override {
        if (!partitioning) {
            if (stk.empty()) {
                done = true;
            } else {
                setupPartition();
            }
            return;
        }

        if (j < high) {
            currentJ = j;
            if (arr[j] <= pivot) {
                i++;
                std::swap(arr[i], arr[j]);
            }
            j++;
        } else {
            // Place pivot in correct position
            std::swap(arr[i + 1], arr[high]);
            int pi = i + 1;

            // Push left and right subarrays onto stack
            if (pi - 1 > low)  stk.push({low, pi - 1});
            if (pi + 1 < high) stk.push({pi + 1, high});

            partitioning = false;
            setupPartition();
        }
    }

    int getJ() override { return currentJ; }
};


int main(int argc, char* argv[]) {

    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;

    SDL_Window* window = SDL_CreateWindow(
        "Sorting Visualizer",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1200, 600, 0
    );
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int arr[150];
    for (int i = 0; i < 150; i++) arr[i] = i + 1;

    std::random_device rd;
    std::mt19937 rng(rd());
    std::shuffle(arr, arr + 150, rng);

    int stepsPerFrame = 1;
    bool paused       = false;
    std::string algoName = "Bubble Sort";

    // Start with bubble sort
    SortingAlgorithm* algo = new BubbleSort(arr, 150);

    bool running = true;
    SDL_Event event;

    while (running) {

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;

            if (event.type == SDL_KEYDOWN) {

                // R → reshuffle
                if (event.key.keysym.sym == SDLK_r) {
                    std::shuffle(arr, arr + 150, rng);
                    delete algo;
                    algo = new BubbleSort(arr, 150);
                    algoName = "Bubble Sort";
                    paused   = false;
                }

                // Space → pause/resume
                if (event.key.keysym.sym == SDLK_SPACE) {
                    paused = !paused;
                }

                // Up → faster
                if (event.key.keysym.sym == SDLK_UP) {
                    stepsPerFrame += 5;
                }

                // Down → slower
                if (event.key.keysym.sym == SDLK_DOWN) {
                    stepsPerFrame = std::max(1, stepsPerFrame - 5);
                }

                // 1 → Bubble Sort
                if (event.key.keysym.sym == SDLK_1) {
                    std::shuffle(arr, arr + 150, rng);
                    delete algo;
                    algo     = new BubbleSort(arr, 150);
                    algoName = "Bubble Sort";
                    paused   = false;
                }

                // 2 → Selection Sort
                if (event.key.keysym.sym == SDLK_2) {
                    std::shuffle(arr, arr + 150, rng);
                    delete algo;
                    algo     = new SelectionSort(arr, 150);
                    algoName = "Selection Sort";
                    paused   = false;
                }

                // 3 → Insertion Sort
                if (event.key.keysym.sym == SDLK_3) {
                    std::shuffle(arr, arr + 150, rng);
                    delete algo;
                    algo     = new InsertionSort(arr, 150);
                    algoName = "Insertion Sort";
                    paused   = false;
                }

                // 4 → Merge Sort
                if (event.key.keysym.sym == SDLK_4) {
                    std::shuffle(arr, arr + 150, rng);
                    delete algo;
                    algo     = new MergeSort(arr, 150);
                    algoName = "Merge Sort";
                    paused   = false;
                }

                // 5 → Quick Sort
                if (event.key.keysym.sym == SDLK_5) {
                    std::shuffle(arr, arr + 150, rng);
                    delete algo;
                    algo     = new QuickSort(arr, 150);
                    algoName = "Quick Sort";
                    paused   = false;
                }
            }
        }

        // Do stepsPerFrame steps
        if (!paused && !algo->isDone()) {
            for (int s = 0; s < stepsPerFrame; s++) {
                if (!algo->isDone()) algo->step();
            }
        }

        // Update title
        std::string title = "Sorting Visualizer | " + algoName +
                            " | Speed: " + std::to_string(stepsPerFrame) +
                            (paused ? " | PAUSED" : " | RUNNING");
        SDL_SetWindowTitle(window, title.c_str());

        // Clear screen
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Draw bars
        for (int k = 0; k < 150; k++) {
            int barWidth  = 1200 / 150;
            int barHeight = arr[k] * 4;
            int x = k * barWidth;
            int y = 600 - barHeight;

            if (algo->isDone()) {
                SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);   // green = done
            } else if (k == algo->getJ() || k == algo->getJ() + 1) {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);   // red = comparing
            } else {
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // white = normal
            }

            SDL_Rect bar;
            bar.x = x;
            bar.y = y;
            bar.w = barWidth - 1;
            bar.h = barHeight;
            SDL_RenderFillRect(renderer, &bar);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    delete algo;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
