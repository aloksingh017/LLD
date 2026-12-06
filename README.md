# 🏛️ Low-Level Design (LLD) in C++

> Design patterns, SOLID principles and interview-style system designs (Zomato-style food ordering, a parking lot, a notification system and more), implemented as runnable, self-contained C++ programs.

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![OOP](https://img.shields.io/badge/OOP-Design%20Patterns-blueviolet?style=for-the-badge)
![SOLID](https://img.shields.io/badge/SOLID-Principles-success?style=for-the-badge)

---

## 📌 About

This repository is my practice ground for **object-oriented design**. Each folder or file takes one design concept and shows it with a small, realistic example and a `main()` that demonstrates it. Several start with a *bad design* for contrast with the *good* one. Everything builds with a standard C++ compiler and needs no external libraries.

## 🧩 What's inside

### SOLID principles: [`solid_priciple/`](solid_priciple/)

| Principle | File | Example |
|---|---|---|
| **S**ingle Responsibility | `SRP.cpp` | E-commerce cart split into `ShoppingCart`, `ShoppingCartPrinter` and `ShoppingCartStorage` |
| **O**pen/Closed | `ocp.cpp` | `Persistence` abstraction with SQL, Mongo and file implementations, so new storage needs no changes to existing code |
| **L**iskov Substitution | `lsp.cpp` | Bank accounts: `DepositOnlyAccount` vs `withdrawableAccount`, so fixed-term accounts never get an invalid `withdraw()` |

### Design patterns

| Pattern | Category | File | Example |
|---|---|---|---|
| **Strategy** | Behavioral | [`strategy_design_pattern_1.cpp`](strategy_design_pattern_1.cpp) | Robots built from interchangeable walk, talk and fly behaviours |
| **Observer** | Behavioral | [`ObserverDesignPattern`](ObserverDesignPattern) | YouTube-style channel notifying its subscribers |
| **Command** | Behavioral | [`CommandDesignPattern.cpp`](CommandDesignPattern.cpp) | Smart-home remote with toggle commands for a light and a fan |
| **Decorator** | Structural | [`DecoratorPattern.cpp`](DecoratorPattern.cpp) | Mario power-ups (height up, gun power, star power) stacked at runtime |
| **Adapter** | Structural | [`AdapterDesignPattern.cpp`](AdapterDesignPattern.cpp) | Adapts an XML data provider to a JSON reporting interface |
| **Simple Factory** | Creational | [`factory design pattern/simple_factory.cpp`](factory%20design%20pattern/simple_factory.cpp) | Burger factory |
| **Factory Method** | Creational | [`factory design pattern/factory_design.cpp`](factory%20design%20pattern/factory_design.cpp) | `SinghBurger` vs `KingBurger` franchises create their own burgers |
| **Abstract Factory** | Creational | [`factory design pattern/abstract_deign.cpp`](factory%20design%20pattern/abstract_deign.cpp) | Meal factories producing matching burger and garlic-bread families |
| **Singleton** | Creational | used in `zomato/`, `notificationSystem/`, `parking_lot.cpp` | Managers and services with one global instance |

### System designs

| System | Location | Patterns used |
|---|---|---|
| 🍅 **Food delivery app (Zomato clone, "TomatoApp")** | [`zomato/`](zomato/) | Strategy (UPI / credit-card payment), Factory (immediate vs scheduled orders), Singleton (`RestaurantManager`, `OrderManager`), inheritance (`DeliveryOrder` / `PickupOrder`). The code is split into models, managers, factories, strategies, services and utils. |
| 🔔 **Notification system** | [`notificationSystem/main.cpp`](notificationSystem/main.cpp) | Decorator (timestamp and signature), Observer (logger and notification engine), Strategy (email, SMS, pop-up), Singleton (`NotificationService`) |
| 🅿️ **Parking lot** | [`amazon__lld/parking_lot.cpp`](amazon__lld/parking_lot.cpp) | Multi-level lot with small, medium and large spots. Motorcycles, cars and buses, where a bus takes consecutive large spots. Singleton `ParkingLot`. |
| 🔍 **Unix `find` command** | [`amazon__lld/unix_find.cpp`](amazon__lld/unix_find.cpp) | Strategy-based file search by size, extension and name |
| 📚 **Book store with text search** | [`amazon__lld/book_store.cpp`](amazon__lld/book_store.cpp) | Book catalogue with a tokenizer and word-frequency analysis |
| 📝 **Document editor** | [`document_editor/`](document_editor/) | `bad_design.cpp` (one monolithic class) vs `good_design.cpp` (`DocumentElement` hierarchy, `Document`, `DocumentEditor`, and a `Persistence` abstraction whose `FileStorage` saves to `document.txt`) |

## 🏗️ Example: TomatoApp class design

```mermaid
classDiagram
    class TomatoApp {
      +searchRestaurants(location)
      +selectRestaurant(user, restaurant)
      +addToCart(user, itemCode)
      +checkoutNow(user, orderType, paymentStrategy)
      +checkoutScheduled(user, orderType, paymentStrategy, time)
      +payForOrder(user, order)
    }
    class RestaurantManager { <<singleton>> }
    class OrderManager { <<singleton>> }
    class OrderFactory { <<abstract>> +createOrder() }
    class PaymentStrategy { <<interface>> +pay(amount) }
    class Order { <<abstract>> }
    TomatoApp --> RestaurantManager
    TomatoApp --> OrderManager
    TomatoApp --> OrderFactory
    OrderFactory <|-- NowOrderFactory
    OrderFactory <|-- ScheduledOrderFactory
    PaymentStrategy <|-- UpiPaymentStrategy
    PaymentStrategy <|-- CreditCardPaymentStrategy
    Order <|-- DeliveryOrder
    Order <|-- PickupOrder
    Order --> PaymentStrategy
    User --> Cart
    Cart --> MenuItem
    Restaurant --> MenuItem
```

## 🚀 Build and run

Every example is a standalone program:

```bash
git clone https://github.com/aloksingh017/LLD.git
cd LLD

g++ -std=c++17 DecoratorPattern.cpp -o decorator && ./decorator
g++ -std=c++17 amazon__lld/parking_lot.cpp -o parking_lot && ./parking_lot
g++ -std=c++17 notificationSystem/main.cpp -o notify && ./notify
g++ -std=c++17 -x c++ ObserverDesignPattern -o observer && ./observer   # file has no .cpp extension

# Zomato clone (header-based modules)
cd zomato && g++ -std=c++17 maim.cpp -o tomato && ./tomato
```

> On Linux and macOS, `zomato/TomatoApp.h` includes `managers/RestaurantManager.h`, but the file on disk is `Restaurantmanager.h`. Rename the file, or fix the include, so the case matches. Windows doesn't care about case.

## 🔭 Future work

- More patterns: Builder, Prototype, Facade, Proxy, Chain of Responsibility, State
- More classic LLD problems: elevator system, Splitwise, BookMyShow, rate limiter
- Add a `CMakeLists.txt` and remove the committed `.exe` binaries

## 👤 Author

**Alok Kumar Singh**
[GitHub](https://github.com/aloksingh017) · [LinkedIn](https://www.linkedin.com/in/aloksingh017/)
