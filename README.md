# MerCInvest - Stock Market Management System

A C implementation of a stock market management system using linked lists for tracking companies and their historical stock quotes.

## Project Overview

This project implements a command-line tool for managing stock market data, including company information and historical price quotes. The system supports various operations such as adding/removing companies and quotes, detecting bankrupt companies, and providing investment suggestions based on different strategies.

## Features

- **Company Management**: Add, edit, remove, and list companies with ticker symbols, names, and sectors
- **Quote Management**: Add, remove, and list historical stock quotes (OHLC data with volume)
- **Data Persistence**: Load market data from CSV files
- **Bankruptcy Detection**: Automatically identifies and removes companies with declining stock prices
- **Investment Suggestions**: Provides buy recommendations based on three different strategies:
  - Top Volume: Companies with highest total trading volume
  - Blue Chips: Companies with highest average closing price
  - Bargain Hunters: Companies with lowest current closing price
- **Two Operation Modes**:
  - `MODE FUNC`: Interactive command mode for testing
  - `MODE Pandora`: Automated testing mode

## Data Structures

The project uses linked lists for dynamic memory management:

- **CompanyNode**: Represents a company with ticker, name, sector, and a linked list of quotes
- **QuoteNode**: Represents a historical quote with date, OHLC prices, and volume
- **Market**: Container managing the list of all companies

## Compilation

Compile the project with:

```bash
gcc -Wall -Wextra -Werror main.c -o main
```

Or with the math library (if needed):

```bash
gcc -Wall -Wextra -Werror -lc main.c -o main
```

## Usage

### MODE FUNC

Run the program in functional mode:

```bash
./main
```

Then enter commands:

```
MODE FUNC
LOAD mercado.csv
COMPANY.LIST
QUOTE.LIST AAA ALL
QUOTE.LIST BBB RANGE 20250101 20250105
QUOTE.ADD CCC 20250106 10.0 10.5 9.5 10.0 1000
QUOTE.REMOVE CCC 20250106
QUOTE.REMOVE.RANGE AAA 20250101 20250105
COMPANY.ADD DDD NewCompany Tech
COMPANY.EDIT DDD UpdatedName Finance
COMPANY.REMOVE DDD
MARKET.PURGE.BANKRUPT
INVEST.SUGGEST 5000 1
END
```

### MODE Pandora

Automated testing mode (for evaluation):

```
MODE Pandora
mercado.csv
```

## CSV File Format

The CSV file uses semicolon (`;`) as delimiter:

**Company lines:**
```
C;TICKER;NAME;SECTOR
```

**Quote lines:**
```
Q;TICKER;YYYYMMDD;OPEN;HIGH;LOW;CLOSE;VOLUME
```

Example:
```
C;AAA;EmpresaA;Tech
C;BBB;EmpresaB;Retail
Q;AAA;20250101;10.0;10.5;9.5;10.0;1000
Q;AAA;20250102;10.5;11.0;10.0;10.8;1500
```

## Commands Reference

| Command | Description |
|---------|-------------|
| `LOAD <file>` | Load market data from CSV file |
| `COMPANY.LIST` | List all companies |
| `QUOTE.LIST <ticker> ALL` | List all quotes for a company |
| `QUOTE.LIST <ticker> RANGE <start> <end>` | List quotes in date range |
| `QUOTE.ADD <ticker> <date> <open> <high> <low> <close> <volume>` | Add a new quote |
| `QUOTE.REMOVE <ticker> <date>` | Remove a specific quote |
| `QUOTE.REMOVE.RANGE <ticker> <start> <end>` | Remove quotes in date range |
| `COMPANY.ADD <ticker> <name> <sector>` | Add a new company |
| `COMPANY.EDIT <ticker> <name> <sector>` | Edit company details |
| `COMPANY.REMOVE <ticker>` | Remove a company |
| `MARKET.PURGE.BANKRUPT` | Remove all bankrupt companies |
| `INVEST.SUGGEST <cash> <strategy>` | Get investment suggestions |

## Bankruptcy Detection

A company is considered bankrupt if:
- It has at least 6 quotes in its history
- The last 6 closing prices are strictly decreasing (c1 > c2 > c3 > c4 > c5 > c6)

Bankrupt companies are automatically removed after each quote insertion.

## Investment Strategies

1. **Strategy 1 (Top Volume)**: Select top 5 companies by total trading volume
2. **Strategy 2 (Blue Chips)**: Select top 5 companies by average closing price
3. **Strategy 3 (Bargain Hunters)**: Select top 5 companies with lowest current closing price

The cash amount is divided equally among the top 5 companies, and the quantity to buy is calculated as: `qty = (cash / 5) / last_close`

## Error Codes

| Code | Description |
|------|-------------|
| 0 | Invalid command or malformed input |
| 1 | File not found or cannot be opened |
| 2 | Company ticker not found |
| 3 | Invalid quote data or company not found |
| 4 | Company already exists |
| 5 | Company not found for edit |
| 6 | Company not found for removal |

## Memory Management

The program uses dynamic memory allocation with `malloc` and ensures all allocated memory is properly freed using `free` before program termination. No memory leaks are present (verified with Valgrind).

## Requirements

- C compiler (GCC recommended)
- Standard C library
- No external dependencies

## Project Structure

```
.
├── main.c          # Main source file
├── README.md       # This file
└── .gitignore      # Git ignore rules
```

## Academic Context

This project was developed for the "Linguagens de Programação 1" course (2025/2026) at the University of Lisbon. It implements a stock market management system using linked lists as required by the course specifications.

## Important Notes

- All string comparisons are case-sensitive
- Company list is maintained in alphabetical order by ticker
- Quote list for each company is maintained in chronological order by date
- Duplicate quotes for the same date trigger a 1% price adjustment (close * 0.99)
- The program follows strict input validation and terminates immediately on errors

## License

This is an academic project. Please check with your institution regarding usage and modification policies.
