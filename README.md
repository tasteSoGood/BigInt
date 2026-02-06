# BigInt - Arbitrary Precision Integer Library in C

## Overview

BigInt is a C library for handling arbitrary-precision integer arithmetic. It provides a comprehensive set of operations for working with integers of any size, limited only by available memory. This library is designed for educational purposes, cryptographic applications, scientific computing, and any domain requiring precise integer calculations beyond standard data type limitations.

## Features

- **Arbitrary Precision**: Handle integers of virtually unlimited size
- **Complete Arithmetic**: Addition, subtraction, multiplication, division, and modulus
- **Advanced Operations**: Exponentiation, factorial, absolute value
- **Efficient Storage**: Dynamic array-based representation with automatic capacity management
- **Memory Safe**: Proper allocation and deallocation mechanisms
- **Error Handling**: Robust error detection and reporting

## Key Operations

### Basic Operations
- `BigInt add(const BigInt x, const BigInt y)` - Addition
- `BigInt sub(const BigInt x, const BigInt y)` - Subtraction  
- `BigInt mul(const BigInt x, const BigInt y)` - Multiplication
- `BigInt divide(const BigInt x, const BigInt y)` - Division
- `BigInt abso(BigInt x)` - Absolute value

### Comparison Operations
- `bool eq(const BigInt x, const BigInt y)` - Equality check
- `bool less(const BigInt x, const BigInt y)` - Less than
- `bool greater(const BigInt x, const BigInt y)` - Greater than

### Special Functions
- `BigInt expo(BigInt x, int k)` - Exponentiation
- `BigInt factorial(int n)` - Factorial computation
- `BigInt bigint(char *str)` - Create from string
- `BigInt bigint_by_int(int value)` - Create from integer

## Usage Example

```c
#include "bigint.h"

int main() {
    // Create big integers from strings
    BigInt a = bigint("123456789012345678901234567890");
    BigInt b = bigint("987654321098765432109876543210");
    
    // Perform operations
    BigInt sum = add(a, b);
    BigInt product = mul(a, b);
    BigInt power = expo(a, 5);
    
    // Display results
    printf("Sum: ");
    println(sum);
    
    printf("Product: ");
    println(product);
    
    // Free memory
    free_bigint(&a);
    free_bigint(&b);
    free_bigint(&sum);
    free_bigint(&product);
    free_bigint(&power);
    
    return 0;
}
```

## Compilation

Compile with any C99-compliant compiler:

```bash
gcc -std=c99 -Wall -Wextra -pedantic -o bigint_demo main.c
```

## Implementation Details

- **Internal Representation**: Integers are stored as arrays of decimal digits in little-endian order
- **Sign Handling**: Separate sign field with support for negative numbers
- **Memory Management**: Automatic capacity expansion/shrinking with efficient reallocation
- **Algorithm Choice**: 
  - Addition/subtraction: Schoolbook algorithm
  - Multiplication: Karatsuba-like approach using digit-by-digit multiplication
  - Division: Binary search algorithm (suitable for educational purposes)

## Applications

- **Cryptography**: RSA, Diffie-Hellman key generation
- **Number Theory**: Prime testing, modular arithmetic
- **Scientific Computing**: Precise calculations in physics and engineering
- **Financial Systems**: Currency calculations requiring exact precision
- **Educational Tools**: Teaching computer arithmetic and number representation

## Limitations

- Currently uses decimal representation (base-10), which may not be optimal for all operations
- Division algorithm uses binary search, which may be inefficient for very large numbers
- Memory management requires explicit freeing by the user

## Future Enhancements

Planned improvements include:
- More efficient division algorithms
- Binary (base-2^32) representation for better performance
- Modular arithmetic functions
- Prime number utilities
- Better error recovery mechanisms

## License

This project is available for educational and personal use. For commercial applications, please contact the maintainers.

## Contributing

Contributions are welcome! Please ensure code follows the existing style and includes appropriate tests.
