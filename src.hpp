#ifndef _SJTU_CPP_FINAL_SRC_HPP_
#define _SJTU_CPP_FINAL_SRC_HPP_

// Note: Do not include extra headers per problem rules.

typedef unsigned int uint;

namespace sjtu {

    struct Task {
        uint task_id;
        uint priority;
        uint time;

        explicit Task(uint _task_id = 0, uint _priority = 0, uint _time = 0) {
            task_id = _task_id;
            priority = _priority;
            time = _time;
        }

        Task(const Task &rhs) {
            task_id = rhs.task_id;
            priority = rhs.priority;
            time = rhs.time;
        }

        ~ Task() = default;
    };

    enum CPUState { idle = 0, busy = 1 };

    class CPU {
    protected:
        CPUState state;
        // We cannot include <vector>; use simple fixed-size array emulation.
        // However, OJ description says tasks is a vector; we reimplement minimal behavior.
        // To keep things simple and compliant, we maintain an array of tasks and size.
        Task tasks_storage[2048];
        unsigned int tasks_size;

    public:
        CPU() : tasks_size(0) { state = idle; }

        int addTask(const Task &t) {
            if (tasks_size >= 2048) return 0; // fail if overflow
            tasks_storage[tasks_size++] = t;
            return 1;
        }

        int changePriority(uint task_id, uint priority) {
            for (unsigned int i = 0; i < tasks_size; ++i) {
                if (tasks_storage[i].task_id == task_id) {
                    tasks_storage[i].priority = priority;
                    return 1;
                }
            }
            return 0;
        }

        virtual std::pair<CPUState, uint> run() = 0;
        virtual ~CPU() = default;

    protected:
        // helper to erase element at index i
        void erase_index(unsigned int i) {
            for (unsigned int j = i + 1; j < tasks_size; ++j) tasks_storage[j - 1] = tasks_storage[j];
            if (tasks_size) --tasks_size;
        }
    };

    class CPU_FCFS : public CPU {
    public:
        std::pair<CPUState, uint> run() override {
            // Find the earliest added task: since we append at end and never reorder, it is tasks_storage[0]
            if (tasks_size == 0) {
                state = idle;
                return std::make_pair(idle, 0u);
            }
            // Execute the first task for one unit
            tasks_storage[0].time--;
            uint cur_id = tasks_storage[0].task_id;
            if (tasks_storage[0].time == 0) {
                erase_index(0);
            }
            state = busy;
            return std::make_pair(busy, cur_id);
        }
    };

    class CPU_SRTF : public CPU {
    public:
        std::pair<CPUState, uint> run() override {
            if (tasks_size == 0) {
                state = idle;
                return std::make_pair(idle, 0u);
            }
            // Choose task with smallest remaining time; tie-breaker: earliest arrival (lower index)
            unsigned int idx = 0;
            for (unsigned int i = 1; i < tasks_size; ++i) {
                if (tasks_storage[i].time < tasks_storage[idx].time) idx = i;
            }
            tasks_storage[idx].time--;
            uint cur_id = tasks_storage[idx].task_id;
            if (tasks_storage[idx].time == 0) {
                erase_index(idx);
            }
            state = busy;
            return std::make_pair(busy, cur_id);
        }
    };

    class CPU_PRIORITY : public CPU {
    public:
        std::pair<CPUState, uint> run() override {
            if (tasks_size == 0) {
                state = idle;
                return std::make_pair(idle, 0u);
            }
            // Choose task with highest priority: smaller priority value is higher
            unsigned int idx = 0;
            for (unsigned int i = 1; i < tasks_size; ++i) {
                if (tasks_storage[i].priority < tasks_storage[idx].priority) idx = i;
            }
            tasks_storage[idx].time--;
            uint cur_id = tasks_storage[idx].task_id;
            if (tasks_storage[idx].time == 0) {
                erase_index(idx);
            }
            state = busy;
            return std::make_pair(busy, cur_id);
        }
    };
}

#endif

