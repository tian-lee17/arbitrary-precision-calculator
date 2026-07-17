# Arbitrary Precision Calculator

A command-line Arbitrary Precision Calculator implemented in **C** using **Doubly Linked Lists**. This calculator performs arithmetic operations on integers of virtually unlimited size, overcoming the limitations of built-in C integer data types.

## 📖 Overview

Standard C integer types (`int`, `long`, `long long`) have fixed storage limits. This project represents each digit of a number as a node in a doubly linked list, allowing calculations on extremely large integers.

The calculator simulates manual arithmetic operations digit by digit, making it suitable for handling numbers much larger than the native integer range.

---

## ✨ Features

- Supports arbitrarily large integers
- Addition (+)
- Subtraction (-)
- Multiplication (*)
- Division (/)
- Handles positive and negative numbers
- Removes unnecessary leading zeros
- Command-line based interface
- Input validation for numbers and operators

---

## 🛠 Technologies Used

- C Programming
- Doubly Linked Lists
- Dynamic Memory Allocation (`malloc`)
- Command Line Arguments

---

## 📂 Project Structure

```
.
├── main.c
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
├── functions.c
├── header.h
└── README.md
```

---

## ⚙️ How It Works

1. Reads two numbers and an operator from the command line.
2. Stores every digit as a node in a doubly linked list.
3. Performs arithmetic one digit at a time.
4. Handles carry and borrow exactly like manual calculations.
5. Displays the final result.

---

## 🚀 Compilation

Compile using GCC.

```bash
gcc *.c -o calculator
```

or

```bash
gcc main.c add.c subtract.c multiply.c divide.c compare.c insert.c -o calculator
```

---

## ▶️ Usage

```bash
./calculator <number1> <operator> <number2>
```

### Examples

Addition

```bash
./calculator 123 + 456
```

Output

```
Result: 579
```

---

Subtraction

```bash
./calculator 1000 - 999
```

Output

```
Result: 1
```

---

Multiplication

```bash
./calculator 12345 * 6789
```

Output

```
Result: 83810205
```

---

Division

```bash
./calculator 24 / 2
```

Output

```
Result: 12
```

---

Negative Numbers

```bash
./calculator -123 + 456
```

Output

```
Result: 333
```

---

## 🧠 Data Structure

Each digit is stored in a node of a doubly linked list.

Example:

```
123456

Head

↓

+---+    +---+    +---+    +---+    +---+    +---+
| 1 |<-->| 2 |<-->| 3 |<-->| 4 |<-->| 5 |<-->| 6 |
+---+    +---+    +---+    +---+    +---+    +---+

                                                     ↑
                                                   Tail
```

This representation allows traversal from both directions, making arithmetic operations efficient.

---

## 📚 Algorithms Used

### Addition
- Traverse from tail to head.
- Add corresponding digits.
- Maintain carry.

### Subtraction
- Compare both numbers.
- Perform borrow when required.
- Remove leading zeros.

### Multiplication
- Perform digit-by-digit multiplication.
- Generate partial products.
- Add partial products.
- Append positional zeros.

### Division
- Repeated subtraction method.
- Continue subtracting until the dividend becomes smaller than the divisor.
- Count the number of successful subtractions to produce the quotient.

---

## ✅ Input Validation

The calculator validates:

- Number of command-line arguments
- Valid operators (+, -, *, /)
- Numeric inputs
- Division by zero

---

## 📌 Limitations

- Supports only integer arithmetic.
- Division uses repeated subtraction, making it inefficient for very large numbers.
- Does not compute the remainder.
- Decimal numbers are not supported.

---

## 🔮 Future Improvements

- Faster division algorithm
- Modulus (%) operation
- Exponentiation
- Factorial
- Support for decimal numbers
- Memory optimization
- Interactive calculator mode

---

## 🎯 Learning Outcomes

This project helped in understanding:

- Doubly Linked Lists
- Dynamic Memory Allocation
- Pointer Manipulation
- Command Line Arguments
- Large Number Arithmetic
- Modular Programming
- Carry and Borrow Algorithms
- Problem Solving in C

---
