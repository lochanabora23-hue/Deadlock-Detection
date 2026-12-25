DEADLOCK DETECTION SYSTEM - PROJECT PACKAGE

Files:
1. Project_Report.pdf - Main project report
2. Source code.c - Code
3. Test_case.pdf  - Test cases
4. README.txt - Compilation and run instructions
5. Execution_screenshots.pdf - Outputs of the code
6. AI_usage_declaration.pdf

IMPORTANT ASSUMPTION:
This project uses a Resource Allocation Graph (RAG) and DFS cycle detection.
It assumes each resource type has exactly ONE instance. Under this assumption,
a directed cycle in the RAG indicates deadlock. The program accepts binary
(0/1) allocation and request matrices.

COMPILE AND RUN (Linux / Ubuntu / WSL):
    gcc deadlock_detection.c -o deadlock_detection
    ./deadlock_detection

SAMPLE TEST 1 - DEADLOCK EXISTS:
    Number of processes: 2
    Number of resource types: 2
    Allocation matrix:
    0 1
    1 0
    Request matrix:
    1 0
    0 1

Expected result:
    Deadlock cycle: P1 -> R1 -> P2 -> R2 -> P1
    Result: DEADLOCK EXISTS.

SAMPLE TEST 2 - NO DEADLOCK:
    Number of processes: 2
    Number of resource types: 2
    Allocation matrix:
    1 0
    0 1
    Request matrix:
    0 0
    0 0

Expected result:
    Result: NO DEADLOCK EXISTS.

