# Monopoly

A terminal-based implementation of the classic Monopoly board game. Co-developed in C++20 as a collaborative group project, this engine demonstrates advanced Object-Oriented Programming (OOP) design, strict memory management, and modern C++ module architecture.

## Scope of Work & Collaboration
This project was co-developed within a team. My specific architectural contributions included:
* Taking primary ownership of the central `GameController` logic, handling turn validation, peer-to-peer trading, and bankruptcy liquidation.
* Implementing the `Player` state entity and continuous wrap-around movement logic.
* Structuring module dependencies and loose coupling to resolve C++20 circular linkage errors.

## Architecture & Design Patterns

* **MVC & Observer Pattern:** The core game state is strictly isolated from the visual output. The `GameController` acts as the Subject, pushing state updates to the `TextObserver` to render the ASCII board, completely decoupling the backend from the CLI interface.
* **Polymorphism & Memory Safety:** The 40-square board utilizes a polymorphic inheritance tree to handle dynamic runtime events. The system enforces robust memory management via `<memory>` (`std::shared_ptr` and `std::unique_ptr`) to guarantee 0 memory leaks across game lifecycles and early terminations.
* **Loose Coupling:** To prevent module linkage errors, `Player` objects do not hold direct pointer arrays to properties. Instead, the `Board` serves as the single source of truth for ownership, allowing the `GameController` to dynamically cross-reference assets during complex transaction algorithms.
