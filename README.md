# CodeKey Programming Syntax

This project is an ESP32 that can literally program itself. This is the instruction set for your self-contained ESP32 coder. All commands follow a Prefix-Argument structure: type the number first, then the command key.

---

## Basic I/O & Control
| Syntax | Function | Description |
| :--- | :--- | :--- |
| `[Pin]O` | **Output** | Set GPIO as an output (do this before H/L). |
| `[Pin]I` | **Input** | Set GPIO as an input. |
| `[Pin]H` | **High** | Set GPIO pin to 3.3V. |
| `[Pin]L` | **Low** | Set GPIO pin to 0V. |
| `[Pin]P` | **PWM** | Output PWM (0-255) to a pin using `tmp` as value. |
| `[Pin]T` | **Toggle** | Flips the current state of the pin. |

---

## Timing
| Syntax | Function | Description |
| :--- | :--- | :--- |
| `[ms]W` | **Wait** | Pause for X milliseconds (e.g., `500W`). |
| `[sec]S` | **Seconds** | Pause for X seconds (e.g., `2S`). |

---

## Math & Variables
| Syntax | Function | Description |
| :--- | :--- | :--- |
| `[Pin]A` | **Analog** | Read Analog pin and store result in `tmp`. |
| `[Val]J` | **Add** | Add value to the `tmp` register. |
| `[Val]K` | **Sub** | Subtract value from the `tmp` register. |
| `[0-9]V` | **Store** | Save `tmp` into variable index 0-9. |
| `[0-9]U` | **Upload** | Recall variable index 0-9 back into `tmp`. |

---

## Logic & Flow
| Syntax | Function | Description |
| :--- | :--- | :--- |
| `[Val]E` | **Equal** | If `tmp` == `Val`, run next line. If not, jump to `N`. |
| `[Val]>` | **Greater** | If `tmp` > `Val`, run next line. If not, jump to `N`. |
| `[Val]<` | **Less** | If `tmp` < `Val`, run next line. If not, jump to `N`. |
| `N` | **Next** | Anchor point for the end of an IF block. |
| `G` | **Goto** | Jump back to the very first line (Loop). |



---

## System Commands
| Syntax | Function | Description |
| :--- | :--- | :--- |
| `D` | **Debug** | Show `tmp` and current `acc` values on LCD. |
| `M` | **Monitor** | Print current `acc` value to Serial Port. |
| `C` | **Clear** | Clear the LCD screen within your program. |
| `R` | **Run** | (Keypad Button) Executes the code buffer. |
| `X` | **Reset** | (Keypad Button) Wipes the code buffer. |

---

## Script Examples

### 1. The 1-Second Blink (Pin 2)
```text
2O 2H 1S 2L 1S G# CodeKey
