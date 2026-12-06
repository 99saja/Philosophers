*This project has been created as part of the 42 curriculum by sal-bost.*

---
# 🍝 Philosophers — Dining Philosophers Problem

## Description

The **Dining Philosophers Problem** is a classic concurrency problem. It is widely used to illustrate challenges in concurrent algorithm design, particularly around **synchronization**, **deadlock**, and **resource sharing**.

### The Scenario

N philosophers sit around a circular table. Between each pair of adjacent philosophers lies a single fork. To eat, a philosopher needs **both** the left and right fork. The cycle of each philosopher's life is:

> **Thinking → Eating → Sleeping → repeat**

The challenge: design a program where no philosopher ever starves, no deadlock occurs, and no data races happen.

### This Implementation

This project implements the mandatory `philo` part of the subject using **POSIX threads (`pthreads`)** and **mutexes**:

- Each philosopher runs as an independent **thread**
- Each fork is protected by a **mutex** to prevent simultaneous use
- A dedicated **monitor thread** watches for death or meal completion
- **Deadlock** is prevented using the odd/even fork-order strategy
- All shared state is protected with appropriate mutexes to avoid data races

### Key Concepts

| Concept | Role in this project |
|---|---|
| `pthread_create` | Spawns one thread per philosopher + monitor |
| `pthread_mutex_t` | Protects forks, shared state, and print output |
| `pthread_join` | Ensures the main thread waits for all threads to finish |
| `gettimeofday` | Millisecond-precision timing for death detection |
| Odd/Even ordering | Fork acquisition order to prevent circular wait (deadlock) |

---

## Instructions

### Compilation

```bash
make
```

To clean object files:
```bash
make clean
```

To remove all compiled files:
```bash
make fclean
```

To recompile from scratch:
```bash
make re
```

### Execution

```bash
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [number_of_times_each_philosopher_must_eat]
```

| Argument | Type | Description |
|---|---|---|
| `number_of_philosophers` | int > 0, ≤ 200 | Number of philosophers (and forks) |
| `time_to_die` | int > 0 | Time in ms before a philosopher dies without eating |
| `time_to_eat` | int > 0 | Time in ms a philosopher spends eating |
| `time_to_sleep` | int > 0 | Time in ms a philosopher spends sleeping |
| `number_of_times_each_philosopher_must_eat` | int > 0 (optional) | If provided, simulation stops once all philosophers have eaten this many times |

### Usage Examples

```bash
# 5 philosophers, die after 800ms, eat for 200ms, sleep for 200ms
./philo 5 800 200 200

# Same, but stop after each philosopher eats 7 times
./philo 5 800 200 200 7

# Edge case: 1 philosopher (will always die — only one fork available)
./philo 1 800 200 200
```

### Expected Output Format

```
<timestamp_in_ms> <philosopher_id> <action>
```

Actions:
- `has taken a fork`
- `is eating`
- `is sleeping`
- `is thinking`
- `died`

Example:
```
0      1 has taken a fork
0      1 has taken a fork
0      1 is eating
200    1 is sleeping
400    1 is thinking
400    2 has taken a fork
...
```

> **Note:** No message should be printed more than 10ms after the actual event.

---

## Project Structure

```
philo/
├── includes/
│   ├── philo.h           # Function prototypes, macros, includes
│   └── philo_struct.h    # All struct definitions (t_data, t_philo, t_time)
├── srcs/
│   ├── philo.c           # Entry point: main(), thread creation and joining
│   ├── init.c            # Initialization of data, mutexes, and philosophers
│   ├── parsing.c         # Argument validation and parsing
│   ├── routine.c         # Philosopher thread routine (eat → sleep → think loop)
│   ├── monitor.c         # Monitor thread: death detection and meal count check
│   ├── actions.c         # Fork acquisition, eating, sleeping, thinking
│   ├── time.c            # get_time_ms(), ph_usleep(), print_action()
│   ├── utils.c           # ph_atoi_strict(), ph_is_valid_number(), simulation_stopped()
│   └── cleanup.c         # Mutex destruction and memory freeing
└── Makefile
```

---

## Technical Design Notes

### Deadlock Prevention: Odd/Even Fork Order

To prevent circular waiting (all philosophers holding one fork and waiting for the next), fork acquisition order is reversed based on philosopher ID:

- **Odd-numbered philosophers** pick up the **right fork first**, then the left
- **Even-numbered philosophers** pick up the **left fork first**, then the right

This breaks the circular dependency and guarantees progress.

### Precise Sleeping

The standard `usleep()` function is inaccurate and does not respond to simulation stop signals. A custom `ph_usleep()` loops in 50µs increments, checking both elapsed time and `simulation_stop` on every iteration, allowing threads to exit immediately when the simulation ends.

### Thread-Safe Death Detection

The monitor thread reads `last_meal` and `meals_count` from each philosopher under `meal_lock`. It writes `simulation_stop` under `death_lock`. All reads of `simulation_stop` from philosopher threads go through `simulation_stopped()`, which also acquires `death_lock`, preventing data races.

---

## Resources

### Official / Academic

- [Wikipedia — Dining Philosophers Problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem) — Original problem statement, deadlock conditions, and Dijkstra's solution

### Documentation & Articles

- [GeeksForGeeks — Get Time in Milliseconds in C++](https://www.geeksforgeeks.org/cpp/how-to-get-time-in-milliseconds-in-cpp/) — Reference for `gettimeofday()` and time measurement techniques
- [Medium — Philosophers 42 Guide (ruinadd)](https://medium.com/@ruinadd/philosophers-42-guide-the-dining-philosophers-problem-893a24bc0fe2) — 42-specific walkthrough of the problem and common pitfalls

### Video Tutorials

- [Philosophers — Full Explanation (YouTube)](https://www.youtube.com/watch?v=zOpzGHwJ3MU) — General overview of the problem and simulation logic
- [Philosophers — Thread & Mutex Deep Dive (YouTube)](https://www.youtube.com/watch?v=ldJ8WGZVXZk) — In-depth explanation of pthreads and mutex usage
- [Philosophers — 42 Project Walkthrough (YouTube)](https://www.youtube.com/watch?v=1myWEH8IGt4) — Step-by-step coding approach for the 42 project
- [Philosophers — Odd/Even Deadlock Prevention (YouTube)](https://www.youtube.com/watch?v=FYUi-u7UWgw) — Explanation of the odd/even fork-ordering strategy used in this project
- [Philosophers — Visualization & Timing (YouTube)](https://youtu.be/VSkvwzqo-Pk?si=PWkBCr6bSf4uL0x2) — Visual simulation of philosopher threads and timing behavior

### AI Usage

During the development of **Philosophers** , AI tools were utilized for educational and quality assurance purposes, as follows:
- **Conceptual Learning:** AI was consulted to deepen understanding of concurrent programming concepts such as thread synchronization, mutex behavior, deadlock prevention strategies, starvation avoidance, and timing accuracy in multithreaded systems.
- **Edge-Case Discovery:** AI was used to generate and explore challenging test scenarios, including single philosopher behavior, timing-sensitive death detection, race-condition risks, odd/even fork acquisition strategies, and extreme argument combinations to improve robustness.
- **Debugging Logic:** AI served as a sounding board for discussing synchronization logic, thread lifecycle behavior, and interpreting unexpected runtime behaviors, helping guide manual refinement of the implementation.