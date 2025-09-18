# C++ CSV Dashboard

This project is a simple command-line dashboard application written in C++. It reads data from a provided spreadsheet file (`.xlsx` or `.csv`) and performs an analysis or displays the data.

## Prerequisites

To compile and run this project, you will need a C++ compiler. The `g++` compiler is a common choice.

- A C++ compiler (like g++)
- Microsoft Excel or a similar program to view `sample.xlsx`

## How to Run

1.  **Clone the repository:**
    ```bash
    git clone <your-repository-url>
    cd <your-repository-directory>
    ```

2.  **Compile the source code:**
    Open a terminal and run the following command to compile `csv_dashboard.cpp` into an executable file.
    ```bash
    g++ csv_dashboard.cpp -o csv_dashboard
    ```

3.  **Run the application:**
    Execute the compiled program, passing the sample data file as an argument.
    ```bash
    ./csv_dashboard sample.xlsx
    ```

## Data

The `sample.xlsx` file is included as an example dataset. The program expects data in this format to function correctly.