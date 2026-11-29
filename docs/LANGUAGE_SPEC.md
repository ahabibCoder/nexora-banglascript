# BanglaScript Language Specification (v1.0.0)

**BanglaScript** is a modern, statically typed, structured programming language designed for clarity, educational excellence, and native computational power.

---

## 1. Lexical Structure

### 1.1 Source Encoding
Source files must be encoded in **UTF-8**. File extension is `.bs`.

### 1.2 Comments
- **Single-line Comments:** Begins with `//` and extends to the end of the line.
- **Multi-line Comments:** Enclosed within `/*` and `*/`.

```javascript
// This is a single-line comment
/*
   This is a multi-line comment in BanglaScript
*/
```

### 1.3 Whitespace
Whitespace (spaces, tabs, newlines) serves as token delimiters and is otherwise ignored except within string literals.

---

## 2. Type System

BanglaScript enforces strict static typing at compile time.

| Type Keyword (Transliterated) | Type Keyword (Bengali Script) | Description | Internal Representation |
| :--- | :--- | :--- | :--- |
| `sonkha` | `সংখ্যা` | 64-bit signed integer | `int64_t` |
| `dosomik` | `দশমিক` | 64-bit IEEE 754 floating point | `double` |
| `bakya` | `বাক্য` | UTF-8 encoded string | `std::string` |
| `sotti` | `সত্যি` | Boolean (`true` / `false`) | `bool` |
| `shunno` | `শূন্য` | Void / Absence of return value | `void` |

---

## 3. Keywords & Identifiers

### 3.1 Reserved Keywords
Both English transliteration (standard CLI/keyboard) and native Bengali script keywords are recognized interchangeably by the lexer:

| English Transliteration | Bengali Script | Semantic Role |
| :--- | :--- | :--- |
| `sonkha` | `সংখ্যা` | Integer type specifier |
| `dosomik` | `দশমিক` | Floating point type specifier |
| `bakya` | `বাক্য` | String type specifier |
| `sotti` | `সত্যি` | Boolean type specifier |
| `shunno` | `শূন্য` | Void return specifier |
| `dhoro` | `ধরো` | Automatic type inference variable declaration |
| `jodi` | `যদি` | Conditional `if` branch |
| `nahole` | `নাহলে` | Conditional `else` branch |
| `jotokhon` / `jotokkhon` | `যতক্ষণ` | `while` loop iteration |
| `ghuriye` | `ঘুরিয়ে` | `for` loop iteration (`ghuriye (dhoro i = 0; i < n; i = i + 1)`) |
| `bondho` / `thamo` | `বন্ধ` / `থামো` | `break` loop termination |
| `chaliyejao` / `chharo` | `চালিয়েযাও` / `ছাড়ো` | `continue` next iteration |
| `kaj` | `কাজ` | Function declaration |
| `ferot` / `ferao` | `ফেরত` / `ফেরাও` | Function `return` statement |
| `dekhao` / `dekho` | `দেখাও` / `দেখো` | Standard output statement (supports multiple arguments) |
| `nao` | `নাও` | Standard input statement |
| `true` / `sotti` | `সত্য` / `সত্যি` | Boolean true literal |
| `false` / `mittha` | `মিথ্যা` | Boolean false literal |

### 3.2 Identifiers
Identifiers must start with an ASCII letter (`a-z`, `A-Z`), underscore (`_`), or a Bengali Unicode letter (`\u0985`–`\u09B9`), followed by letters, digits (`0-9` or `০-৯`), or underscores.

---

## 4. Operators and Precedence

Listed from highest to lowest precedence:

1. **Primary Expressions:** Literals, Variables, Parenthesized Expressions `( )`, Function Calls `f(...)`
2. **Unary Operators:** Negative `-`, Logical NOT `!` / `na`
3. **Multiplicative:** Multiplication `*`, Division `/`, Modulo `%`
4. **Additive:** Addition `+`, Subtraction `-`, String Concatenation `+`
5. **Relational:** Less Than `<`, Less or Equal `<=`, Greater Than `>`, Greater or Equal `>=`
6. **Equality:** Equal `==`, Not Equal `!=`
7. **Logical AND:** `&&` / `ebong`
8. **Logical OR:** `||` / `othoba`
9. **Assignment:** `=`

---

## 5. Grammar & Syntax Examples

### 5.1 Variable Declarations & Scope
```javascript
sonkha age = 22;
dosomik gpa = 3.85;
bakya name = "Hujaifa";
sotti isEnrolled = true;

{
    // Nested scope: variable shadowing is legal but isolated
    sonkha age = 30;
    dekhao(age); // prints 30
}
dekhao(age); // prints 22
```

### 5.2 Control Flow
```javascript
sonkha score = 85;

jodi (score >= 90) {
    dekhao("Grade: A+");
} nahole jodi (score >= 80) {
    dekhao("Grade: A");
} nahole {
    dekhao("Grade: Other");
}
```

### 5.3 Loops with Break and Continue
#### While Loop (`jotokhon`):
```javascript
sonkha count = 0;

jotokhon (count < 10) {
    count = count + 1;
    jodi (count == 3) {
        chaliyejao; // continue
    }
    jodi (count == 8) {
        bondho; // break
    }
    dekhao(count);
}
```

#### For Loop (`ghuriye`):
```javascript
ghuriye (dhoro i = 0; i < 5; i = i + 1) {
    dekhao("Iteration:", i);
}
```

### 5.4 Arrays (1D & 2D)
```javascript
// 1D Array with initializer:
sonkha nums[5] = {10, 20, 30, 40, 50};
dekhao(nums[0]); // 10

// 2D Array / Matrix:
sonkha grid[3][3];
grid[0][0] = 1;
grid[1][1] = 5;
grid[2][2] = 9;
dekhao(grid[1][1]); // 5
```

### 5.5 Functions & Recursion
```javascript
kaj jog(sonkha a, sonkha b) {
    ferot a + b;
}

kaj factorial(sonkha n) {
    jodi (n <= 1) {
        ferot 1;
    }
    ferot n * factorial(n - 1);
}

sonkha res = factorial(5);
dekhao(res); // prints 120
```

---

## 6. Standard Library & Built-in I/O

- `dekhao(...)` / `dekho(...)` — Prints values (supports multiple expressions separated by commas) followed by a newline.
- `nao(variable);` — Reads a value corresponding to the variable's type from standard input.

### 6.1 Extended Standard Library (45+ Functions)
- **Math:** `borgomul(x)`, `ghat(b, e)`, `niche(x)`, `upore(x)`, `kache(x)`, `niratek(x)`, `choto(a, b)`, `boro(a, b)`, `lotto()`, `sin_kon(x)`, `cos_kon(x)`, `tan_kon(x)`, `log_man(x)`
- **Strings & Collections:** `dorghyo(s)`, `kato(s, ...)`, `boroHater(s)`, `chotoHater(s)`, `chhanto(s)`, `chhanto_shuru(s)`, `chhanto_shesh(s)`, `khojo(s, sub)`, `shesh_khojo(s, sub)`, `angsho(s, start, end)`, `bodlo(s, old, new)`, `ache_text(s, part)`, `shuru_diye(s, p)`, `shesh_diye(s, p)`, `baro(s, n)`, `okkhor(s, i)`, `okkhor_code(s, i)`, `tulona_text(a, b)`
- **Type Conversions:** `lipi(val)`, `purno_sonkhya(val)`, `doshomik_sonkhya(val)`, `dhoron(val)`, `bondho_program(code)`
- **File System:** `poro(path)`, `lekho(path, data)`, `joro_lekho(path, data)`, `ache_ki(path)`, `file_akar(path)`, `folder_banao(path)`, `muke_felo(path)`, `file_rename(old, new)`, `kaj_directory()`
- **System & Environment:** `somoy()`, `tarikh_ekhon()`, `shomoy_ekhon()`, `process_ghum(ms)`, `os_naam()`, `bibhag()`, `cpu_sonkha()`, `poribesh(name)`, `chalan(cmd)`
