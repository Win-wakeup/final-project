# Store Inventory and Multi-Batch Pricing System

A command-line store simulator written in C11. The program imports stock into FIFO batches, maintains a product catalog and shopping carts, processes promotions and gifts, records revenue, cost and profit, and persists its complete state in a deterministic text format.

## Build

```bash
make
```

This builds the `inventory` executable with `gcc -std=c11 -Wall -Wextra`. Only the C standard library is used.

## Run

```bash
./inventory < input.txt
```

Commands are read from standard input, one per line. The program prints only the output required by the specification and ends with `BYE` after `QUIT`.

Supported commands:

- `IMPORT <file>` — import batches from a stock file
- `PRICE <pid> <price>` — set or update a selling price
- `QUERY <pid>` — show price, stock, and remaining batches
- `REPORT` — show stocked products and accumulated totals
- `CART <cid>` — create or select a shopping cart
- `ADD <cid> <pid> <qty>` — add a quantity to a cart
- `CHECKOUT <cid>` — validate, price, deduct FIFO stock, award gifts, print a receipt, and close the cart
- `PROMO <A> <N> <B> <P>` — set the current promotion (buy at least `N` of A, B is sold at `P`%)
- `SAVE <file>` / `LOAD <file>` — save or restore the complete non-cart state
- `QUIT` — print `BYE`, free all dynamic memory, and return 0

## Project structure

| File | Responsibility |
| --- | --- |
| `main.c` | Reads lines with `fgets`, splits each line with `strtok`, converts numeric arguments with `atoi`, and dispatches to the business functions declared in `store.h`. |
| `store.h` | Declares `Batch`, `Product`, `CartItem`, `Cart`, and `Promotion`, plus the global variables and all function prototypes. |
| `store.c` | Defines the global state and implements the command handlers: import, price, query, report, cart operations, checkout, promotion, save/load, and `free_all`. |
| `product.c` | Product list operations: sorted insertion, stock and inventory-value queries, and product cleanup. |
| `batch.c` | Per-product FIFO batch lists: tail append, FIFO consumption returning cost, and batch cleanup. |
| `cart.c` | Shopping-cart list and per-cart item lists sorted by product ID. |

## Design highlights

- Products, batches, carts, and cart items are dynamically allocated linked lists.
- Batches are appended at the tail and consumed from the head, preserving FIFO order. Batch IDs come from one global increasing counter and are never reused within a restored state timeline.
- Checkout validates every item before deducting any stock. A failed checkout closes the cart but changes neither stock nor accumulated totals.
- Promotion pricing uses `(price * quantity * P + 50) / 100` for nearest-dollar rounding. Gift selection rescans all priced, in-stock products after each gift and chooses the smallest `price - oldest batch cost`, breaking ties by smaller product ID.
- SAVE writes the five required sections in order and preserves prices (including `-1` for unpriced products), full names, promotion, totals, remaining batches, and the next batch ID. LOAD opens the file before clearing state, restores batch IDs and FIFO order, closes all carts, and prints `OK LOAD` only after a successful restore.
- `free_all()` releases products with their batches, carts with their items, and the promotion node before normal termination.

## Testing

The program was built warning-free and checked with the course-provided public test harness (`checker.c` / `tests/`, not included in this repository):

```text
PASS P01
PASS P02
PASS P03
PASS P04
PASS P05
PASS P06
PASS P07
PASS P08
PASS P09
PASS P10
Result: 10 of 10 tests passed.
```

Additional verification included 24 hand-written boundary scenarios and 53,158 randomized differential cases under AddressSanitizer, covering FIFO boundaries, validation order, shared stock, promotion rounding, gift selection, whitespace/CRLF handling, save/load rollback, and maximum specified quantities. See `report.pdf` for the full design report, testing notes, problems encountered, fixes, and AI-use disclosure.
