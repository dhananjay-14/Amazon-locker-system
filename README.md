<div align="center">

# 📦 Amazon Locker — Self‑Service Package Delivery System

**A low‑level design (LLD) implementation of an Amazon Locker pickup backend in C++**

A clean, object‑oriented backend that models the core domain of a self‑service
locker delivery platform — lockers, slots, bookings, agents and packages — built
using classic Gang‑of‑Four design patterns with thread‑safe state mutations.

</div>

---

## 📖 Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [Tech Stack](#-tech-stack)
- [Architecture](#-architecture)
- [Design Patterns Used](#-design-patterns-used)
- [Project Structure](#-project-structure)
- [Domain Model](#-domain-model)
- [How It Works](#how-it-works)
- [Getting Started](#getting-started)
- [Sample Run](#sample-run)
- [Request Flow](#request-flow)
- [Concurrency & Thread Safety](#concurrency--thread-safety)
- [Future Enhancements](#future-enhancements)
- [What This Project Demonstrates](#what-this-project-demonstrates)

---

## 📝 Overview

**Amazon Locker** is a console‑based self‑service package delivery backend that
demonstrates how to design a real‑world logistics domain using object‑oriented
principles. It focuses on the **Low‑Level Design** of the system — the kind
typically asked in backend engineering interviews — and showcases a layered,
service‑oriented architecture with clear separation of concerns.

The system lets an operator seed lockers (grouped by zip code), the slots inside
each locker (each with a size), and delivery agents serving a zip code. A user
can then discover eligible lockers for their package, pick a slot that fits,
reserve it, and have an agent assigned for pickup.

> This project was built to demonstrate strong object‑oriented design,
> SOLID principles, concurrency‑aware state management, and the application
> of classic design patterns in a realistic backend context.

---

## ✨ Features

- 🗄️ **Locker management** — register lockers per zip code with available‑slot counts.
- 📐 **Slot inventory** — add slots of varying sizes to a locker; slots track availability and whether they can fit a package.
- 🔎 **Eligibility search** — find lockers in a zip code that have an available slot large enough for a package, then drill down to eligible slots in a chosen locker.
- 🎟️ **Booking & reservation** — reserve a slot for a user/package, which atomically marks the slot occupied and decrements the locker's free count.
- 🚚 **Agent assignment** — assign a delivery agent for pickup based on the locker's zip code using a pluggable assignment strategy.
- 🔐 **Thread‑safe mutations** — slot occupation and locker counter updates are guarded by `std::mutex` to prevent race conditions under concurrent access.
- 🧭 **Orchestration layer** — `BookingService` composes `LockerService` and `AgentService`, exposing a unified booking API to the client.
- 🗂️ **Multi‑index in‑memory stores** — services maintain secondary indexes (lockers by zip code, agents by zip code, slots by ID) for efficient lookups.

---

## 🛠️ Tech Stack

| Layer            | Choice                          |
| ----------------| ------------------------------- |
| Language         | C++ (C++11 compatible)          |
| Paradigm        | Object‑Oriented Programming     |
| Concurrency     | `std::mutex`, `std::lock_guard` |
| Data Structures | `std::map`, `std::vector`       |
| Build           | `g++` / `clang++` (single‑file)  |
| Architecture     | Layered + Service‑Oriented      |

---

## 🏗️ Architecture

The system follows a **layered architecture** with a clear separation between
the client, an orchestration service, business services, domain models and
cross‑cutting assignment strategies.

```
┌─────────────────────────────────────────────────────────────┐
│                        Client (main.cpp)                     │
│       Drives the booking flow via BookingService              │
└──────────────────────────────┬──────────────────────────────┘
                               │ uses
                               ▼
┌─────────────────────────────────────────────────────────────┐
│                   BookingService (Orchestrator)              │
│   Composes LockerService + AgentService and exposes a       │
│   unified booking/reservation API to clients                │
└───────────────┬─────────────────────────────┬───────────────┘
                │ delegates to                │ delegates to
                ▼                             ▼
┌──────────────────────────┐      ┌──────────────────────────┐
│      LockerService       │      │       AgentService       │
│  (lockers + slots index) │      │   (agents by zip code)   │
└──────────────┬───────────┘      └──────────────┬──────────┘
               │ owns                            │ uses
               ▼                                 ▼
┌──────────────────────────┐      ┌──────────────────────────┐
│        SlotService       │      │   SimpleAssignmentStrategy│
│    (slots by id index)   │      │   (pluggable strategy)    │
└──────────────┬───────────┘      └──────────────────────────┘
               ▼
┌─────────────────────────────────────────────────────────────┐
│                       Domain Models                          │
│      Locker · Slot · Booking · Agent · Package · User       │
└─────────────────────────────────────────────────────────────┘
```

### Layer responsibilities

1. **Client layer** — `main.cpp` is the entry point. It wires up the services,
   constructs `BookingService` with its dependencies, seeds lockers/slots/agents
   and simulates a user journey (find lockers → pick slot → reserve → assign agent).

2. **Orchestration layer** — `BookingService` is the central service that
   coordinates locker/slot eligibility, reservation and agent assignment. It
   receives `LockerService` and `AgentService` via constructor injection.

3. **Service layer** — `LockerService` owns lockers (by ID and by zip code) and
   delegates slot storage to `SlotService`; `AgentService` owns agents grouped by
   zip code and delegates agent selection to an assignment strategy.

4. **Model layer** — Plain domain objects (`Locker`, `Slot`, `Booking`, `Agent`,
   `Package`, `User`) encapsulating their own data, ID generation and (for
   `Locker`/`Slot`) thread‑safe state transitions.

5. **Strategy layer** — Agent assignment is abstracted behind the
   `SimpleAssignmentStrategy`, allowing different selection rules (round‑robin,
   least‑loaded, nearest) to be plugged in without touching `AgentService`.

---

## 🧩 Design Patterns Used

| Pattern              | Where it's used                                         | Why                                                                 |
|----------------------|----------------------------------------------------------|---------------------------------------------------------------------|
| **Strategy**         | `SimpleAssignmentStrategy` for agent pickup assignment  | Makes agent‑selection rules interchangeable and open for extension (OCP). |
| **Dependency Injection** | `BookingService(LockerService&, AgentService&)`     | Services are composed, not hard‑created — easy to mock/extend.     |
| **Service Locator (lite)** | `SlotService` resolves slots by ID for `LockerService` | Centralizes slot storage behind a single lookup interface.        |
| **Repository (lite)**| `LockerService` / `AgentService` act as in‑memory repos | Centralizes data access and query logic per entity with indexes.   |
| **Factory Method (lite)** | Each model generates its own ID (`L1`, `S1`, `B1`…) | Encapsulates ID‑generation rules inside the entity.               |

### SOLID principles in practice

- **S**ingle Responsibility — each service/model has one reason to change; `LockerService` manages lockers, `SlotService` manages slots, `AgentService` manages agents.
- **O**pen/Closed — new agent‑assignment rules can be added via new strategies without modifying `AgentService`.
- **L**iskov Substitution — any assignment strategy can substitute for the existing one transparently.
- **I**nterface Segregation — services expose only the methods relevant to their entity.
- **D**ependency Inversion — `BookingService` depends on `LockerService`/`AgentService` abstractions injected via its constructor.

---

## 📂 Project Structure

```
amazon-locker/
├── main.cpp                      # Entry point — simulates the booking user journey
├── models/                       # Domain entities (data + ID generation)
│   ├── Locker.cpp                #   thread-safe slot add / counter decrement
│   ├── Slot.cpp                  #   thread-safe availability + canFitPackage()
│   ├── Booking.cpp
│   ├── Agent.cpp
│   ├── Package.cpp
│   └── User.cpp
├── services/                     # Business logic + in-memory stores
│   ├── LockerService.cpp         #   lockers by id / by zip code, eligibility filter
│   ├── SlotService.cpp           #   slots by id
│   ├── BookingService.cpp        #   orchestrator: reserve + assign agent
│   └── AgentService.cpp          #   agents by zip code, delegates to strategy
└── strategy/
    └── assignment_strategy.cpp   # Pluggable agent-assignment strategy
```

---

## 🗃️ Domain Model

```
Locker 1 ─── * Slot          (a locker contains many slots of varying sizes)
Locker * ─── 1 ZipCode       (lockers are grouped by zip code for search)
Agent  * ─── 1 ZipCode       (agents serve a zip code; assigned per pickup)
User   1 ─── * Booking       (a user can hold many bookings)
Booking 1 ── 1 Slot          (a booking reserves exactly one slot)
Booking 1 ── 1 Agent         (a booking is serviced by one agent)
```

- A **Locker** lives in a zip code and tracks its available‑slot count (`L#` id).
- A **Slot** has a size and an availability flag; `canFitPackage(size)` checks capacity (`S#` id).
- A **Booking** ties a user, locker, slot, package and (later) an agent together (`B#` id).
- An **Agent** serves a zip code and is assigned to a booking for pickup (`A#` id).
- A **Package** / **User** represent the item being delivered and the recipient.

---

## ⚙️ How It Works

1. **Bootstrapping** — `main.cpp` instantiates `LockerService` and `AgentService`,
   then constructs `BookingService` by injecting both.
2. **Seeding** — Lockers are added per zip code, slots of various sizes are added
   to each locker, and agents are registered against their zip codes.
3. **Find eligible lockers** — The user enters a zip code and package size;
   `BookingService` delegates to `LockerService`, which filters lockers in that
   zip code that have at least one available slot large enough for the package.
4. **Find eligible slots** — The user picks a locker; `LockerService` returns the
   slots in that locker that are available and can fit the package.
5. **Reserve a slot** — The user picks a locker + slot; `BookingService.reserveSlot`
   marks the slot occupied (thread‑safe), decrements the locker's free count, and
   creates a `Booking`.
6. **Assign an agent** — `BookingService.assignAgentForPickup` asks
   `AgentService` for an agent in the locker's zip code, which delegates to the
   `SimpleAssignmentStrategy`, and finally links the agent to the booking.

---

## 🚀 Getting Started

### Prerequisites

- A C++ compiler supporting C++11 or later (`g++` or `clang++`) — required for
  `std::mutex`, `std::lock_guard` and `std::shared_ptr`.

### Build & Run

```bash
# Clone the repository
git clone https://github.com/<your-username>/amazon-locker.git
cd amazon-locker

# Compile
g++ -std=c++11 -pthread main.cpp -o amazon-locker

# Run
./amazon-locker
```

> The project is intentionally compiled as a single translation unit — `main.cpp`
> `#include`s the service `.cpp` files, which in turn pull in the models and the
> assignment strategy. This keeps the build command minimal for an LLD demo.
> `-pthread` is recommended because the models use `std::mutex`.

---

## 💻 Sample Run

```
Lockers and agents added to the system.
Please press enter you zipcode and package size to find eligible lockers and slots for booking.
12345 12
Eligible Lockers for booking:
Locker ID: L1, Available Slots: 2
Locker ID: L2, Available Slots: 1
Please press enter you locker id to find eligible slots for booking.
L1
Eligible Slots for booking:
Slot ID: S1, Size: 10
Slot ID: S2, Size: 20
Please press enter you locker id and slot id to reserve the slot for booking.
L1 S2
Slot reserved for booking. Booking ID: B1
Please press enter to assign an agent for pickup.

Booking ID: B1, User ID: user1, Locker ID: L1, Slot ID: S2, Agent ID: A1, Package ID: package1
Assigned Agent: Agent 1
```

---

## 🔁 Request Flow

### Reserve a slot

```
User Input (lockerId, slotId, packageId)
        │
        ▼
BookingService.reserveSlot()
        │
        ├──► LockerService.markSlotAsOccupied()
        │          ├──► Locker.decrementAvailableSlots()   [mutex-guarded]
        │          └──► Slot.markAsOccupied()               [mutex-guarded]
        │
        └──► BookingService.createBooking()  ──►  stores Booking
        │
        ▼
   Returns Booking
```

### Assign an agent for pickup

```
User Input (zipCode, bookingId)
        │
        ▼
BookingService.assignAgentForPickup()
        │
        ▼
AgentService.assignAgentForPickup(zipCode)
        │
        ▼
SimpleAssignmentStrategy.assignAgentForPickup(agents)  ──►  picks an agent
        │
        ▼
Booking.assignAgent(agentId)  ──►  updates the booking
        │
        ▼
   Returns Agent
```

---

## 🔐 Concurrency & Thread Safety

Real locker systems handle many concurrent reservations, so the mutable state is
guarded against data races:

- **`Slot::markAsOccupied()`** wraps the availability flip in a
  `std::lock_guard<std::mutex>`, so two concurrent reservations can't both claim
  the same slot.
- **`Locker::addSlot()`** and **`Locker::decrementAvailableSlots()`** guard the
  slot list and the available‑slot counter with a per‑locker mutex, keeping the
  counter consistent with the actual number of free slots.
- Each `Locker` and `Slot` owns its own `shared_ptr<mutex>`, so contention is
  scoped per entity rather than a single global lock.

> This makes the reservation path safe to call from multiple threads, modeling
> how a real backend would serve concurrent pickup requests.

---

## 🔮 Future Enhancements

- **OTP‑based pickup** — generate a one‑time code the customer uses to open the
  locker, with expiry and retry limits.
- **Slot‑size optimization** — pick the *smallest fitting* slot (best‑fit) instead
  of any fitting slot, to preserve larger slots for bigger packages.
- **Pluggable assignment strategies** — round‑robin, least‑loaded and
  nearest‑agent selection behind a common `AssignmentStrategy` interface.
- **Concurrency hardening** — add booking expiry, idempotency keys and optimistic
  locking to make reservations safe under retries and partial failures.
- **Persistence** — swap the in‑memory maps for a database (PostgreSQL/MySQL)
  behind a repository interface.
- **REST API** — expose the booking service over HTTP using a C++ web framework
  (e.g. Crow / Pistache) for a real backend service.
- **Notifications** — SMS/email/webhook notifications when a package is delivered
  or picked up.
- **Returns & refunds** — a reverse flow for returning items via the same lockers.

---
<div align="center">

<sub>Built as a Low‑Level Design exercise.</sub>

</div>
