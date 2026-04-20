# Expression Evaluator (C++)

A C++ program that parses and evaluates mathematical expressions using the with an operator/operand stack approach.

---

## Features

- Evaluates arithmetic expressions from a string input
- Supports `+`, `-`, `*`, `/` operators
- Handles operator precedence correctly (e.g., `3 + 4 * 2 = 11`)
- Clean OOP design with encapsulated helper methods

---

## Project Structure

```
ExpressionEvaluator/
├── ExpressionEvaluator.h    # Class declaration
├── ExpressionEvaluator.cpp  # Class implementation
└── main.cpp                 # Entry point
```

---

## How It Works

The `ExpressionEvaluator` class takes a mathematical expression as a string and evaluates it.

- **Private members** handle internal logic (`precedence`, `applyOperator`, `expr`)
- **Public members** expose only what the user needs (`constructor` + `evaluate()`)

---

## Usage

```cpp
#include "ExpressionEvaluator.h"
#include <iostream>

int main() {
    ExpressionEvaluator eval("3 + 4 * 2");
    std::cout << eval.evaluate(); // Output: 11
    return 0;
}
```

---

## Building & Running

### Compile
```bash
g++ main.cpp ExpressionEvaluator.cpp -o evaluator
```

### Run
```bash
./evaluator
```

---


---

## License

This project is open source and available under the [MIT License](LICENSE).