# 💸 Expense Sharing System

A command-line group-expense splitter written in C — think Splitwise, but as a
learning project: linked lists, file persistence, and a real debt-simplification
algorithm, all built from scratch with no external libraries.

## Features

- **Multiple groups** — create separate expense groups (e.g. `Goa Trip`,
  `Flatmates`), each with its own persisted data.
- **Two ways to split a bill:**
  - **Equal split** — one payer, cost divided evenly among everyone.
  - **Unequal / Custom split** — supports **multiple payers** and **custom,
    unequal shares** per person (e.g. Amit paid ₹200, Bala paid ₹100; Amit
    owes ₹250, Bala owes ₹50) — validated so the numbers always add up.
- **Per-person balance sheet** — see, at a glance, who's owed money and who
  owes money, aggregated across every expense in the group.
- **Debt simplification** — a greedy min-cash-flow algorithm that works out
  the fewest possible payments needed for everyone to settle up, instead of
  everyone paying everyone back individually.
- **Partial & full settlements** — pay down a debt in installments, with
  automatic overpayment protection.
- **Payment verification by reference ID.**
- **Exportable text reports** and a full transaction ledger view.
- **Data persists to disk** — close the program and reopen a group later;
  nothing is lost.
- **Input validation everywhere** — no crashes or infinite loops on bad
  input (letters where numbers are expected, out-of-range counts, etc.).

## Quick start

```bash
make                        # compiles with -Wall -Wextra -std=c11 (zero warnings)
./EXPENSESHARINGSYSTEM   # run it
```

On Windows (MinGW/MSYS2), `make` produces `EXPENSESHARINGSYSTEM.exe` — run
that instead. See the menu prompts to create a group and start adding
expenses.

## Example session

```
--- Group Management ---
1.Create new group
2.Switch to existing group
3.Exit
Enter choice: 1
Enter new group name: Goa Trip

--- Expense Sharing System (Goa Trip) ---
1.Add Expense
...
Enter choice: 1

How do you want to split this expense?
1.Equal split (one payer, shared equally among everyone)
2.Unequal / Custom split (multiple payers and/or custom shares allowed)
Enter choice: 2
Enter total bill amount: 300
Enter number of participants: 3
Participant 1 name: Amit
Amount Amit paid: 200      Amount Amit owes: 100
Participant 2 name: Bala
Amount Bala paid: 100      Amount Bala owes: 100
Participant 3 name: Chetan
Amount Chetan paid: 0      Amount Chetan owes: 100
...
Enter choice: 10   (Simplify debts)

======= Simplified Settlement Plan =======
Chetan pays Amit Rs.100.00
```

## How it works (design notes)

- **Data model:** every participant in a transaction gets one ledger row
  storing what they *paid* and what they *owe*. This single design
  naturally supports one payer + equal split, one payer + custom shares,
  and multiple payers, without needing separate code paths.
- **Balance sheet:** a second linked list aggregates `totalPaid` and
  `totalOwed` per person across *all* transactions, so `net = totalPaid −
  totalOwed` always reflects someone's true standing in the group — not
  just their status on one bill.
- **Debt simplification:** repeatedly matches the biggest creditor with
  the biggest debtor and settles the smaller of the two amounts, until
  everyone nets to zero. This is the same core idea real expense-splitting
  apps use to minimize the number of payments a group has to make.
- **Settlement crediting:** when someone pays down a debt, the credit is
  returned to whichever payer(s) on that transaction have a genuine
  surplus (paid more than their own share) — split proportionally if
  there's more than one — rather than to a payer who merely covered their
  own share.
- **Persistence:** each group's ledger and balance sheet are saved to
  `<group>_data.txt` and `<group>_members.txt` respectively, in plain
  text, so they're easy to inspect or debug directly.

## Known limitations

- Deleting a ledger entry doesn't retroactively adjust the balance sheet —
  by design, the balance sheet is meant to be trusted as the live "current
  standing" source, while the ledger is the historical record of what was
  originally agreed.
- Member/name lookups are linear search — fine for typical group sizes,
  but wouldn't scale to very large groups.
- No GUI — this is intentionally a CLI project.