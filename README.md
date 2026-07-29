# <h1 align="center"><b>QUEUECRAFT</b></h1> 

QueueCraft is a C++ queueing theory calculation engine and GUI suite designed for analyzing Markovian and non-Markovian analytical queue models.

---

## Project Architecture

```text
QUEUECRAFT/
├── engine/
│   ├── include/          # Engine Header Files (.h)
│   │   ├── Distribution.h     # Probability distribution types
│   │   ├── QueueModel.h       # Abstract base model class
│   │   ├── QueueValidator.h   # Input and stability validation
│   │   ├── TimeUnit.h         # Time conversion helpers
│   │   ├── mm1.h / mmc.h      # Markovian queue models
│   │   ├── mg1.h / mgc.h      # General service queue models
│   │   └── gg1.h / ggc.h      # General arrival & service models
│   └── src/              # Engine Source Implementations (.cpp)
│       ├── QueueValidator.cpp
│       ├── mm1.cpp / mmc.cpp
│       ├── mg1.cpp / mgc.cpp
│       └── gg1.cpp / ggc.cpp
├── gui/                  
└── main.cpp              # Engine entry point & testing CLI
```

---

## Module & Class Overview

### Core & Utilities

- **QueueModel (QueueModel.h):** Base interface defining uniform calculation methods ($L_q, L_s, W_q, W_s, P_0, \rho$) across all models using polymorphism.

- **QueueValidator (QueueValidator.h):** Centralized validator for input sanity checks ($\lambda > 0, \mu > 0, s \ge 1$) and system stability verifications ($\rho < 1$).

- **Distribution (Distribution.h):** Defines distribution enums (Exponential, Deterministic, General, etc.) required for non-Markovian calculations.

- **TimeUnit (TimeUnit.h):** Handles internal time unit conversions (Seconds, Minutes, Hours, Days).

### Queue Models

- **MM1 (mm1.h / mm1.cpp):** Single-server model ($M/M/1$).
- **MMc (mmc.h / mmc.cpp):** Multi-server model ($M/M/c$).
- **MG1 (mg1.h / mg1.cpp):** Single-server general service model ($M/G/1$).
- **MGc (mgc.h / mgc.cpp):** Multi-server general service model ($M/G/c$) using approximations.
- **GG1 (gg1.h / gg1.cpp):** Single-server general model ($G/G/1$) with approximations.
- **GGc (ggc.h / ggc.cpp):** Multi-server general model ($G/G/c$) approximation suite.

--- 

## How to Build and Run (C++ Engine)

### Direct Terminal Compilation (`g++`)

You can compile and run the engine using either of the following paths:

#### **Option A: From the Project Root Directory (`QueueCraft/`)**

- **Windows (PowerShell / CMD):**

```Bash
  g++ -std=c++17 engine/main.cpp engine/src/*.cpp -I engine/include -o QueueCraft.exe
  .\QueueCraft.exe
```

- **Linux / macOS:**

```Bash
g++ -std=c++17 engine/main.cpp engine/src/*.cpp -I engine/include -o QueueCraft
./QueueCraft
```

#### **Option B: From inside the engine/ Directory**

If your terminal is navigated directly inside QueueCraft/engine/:

- **Windows (PowerShell / CMD):**

```Bash
g++ -std=c++17 main.cpp src/*.cpp -I include -o QueueCraft.exe
.\QueueCraft.exe
```

- **Linux / macOS:**

```Bash
g++ -std=c++17 main.cpp src/*.cpp -I include -o QueueCraft
./QueueCraft
``` 

### Command Breakdown:

- **std=c++17:** Enables C++17 standard features.
- **engine/main.cpp engine/src/*.cpp:** Compiles main.cpp and all backend model implementations in src/.
- **-I engine/include (or -I include):** Directs the compiler to search inside include/ for header files like TimeUnit.h and QueueModel.h.
- **-o QueueCraft:** Generates the compiled executable output.