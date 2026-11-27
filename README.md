PARKING MANAGEMENT SYSTEM - Programming Fundamentals Final Project

Group Leader : Mohammed Owais Lakho  (26K-0838) - menu, parking status, statistics, clear data
Group Member : Muhammad Hussain Khan (26K-0827) - add, search, exit, fee, files, history

FOLDER CONTENTS
  main.c                          the complete program
  parking.txt                     parked vehicles + totals (3 sample vehicles)
  history.txt                     bills of exited vehicles (4 sample bills)
  backup_sample_data/             copies of the two sample files (to restore after "Clear All Data")
  docs/Viva_Guide.pdf             viva guide: shared basics, Hussain's part, Owais's part, demo split, Q&A
  docs/Program_Plan.pdf           what the program does, features, fee, files, flow, error handling
  docs/Sample_Run.txt             a full example run with typed inputs and outputs
  docs/Project_Proposal.jpg       the original project proposal

HOW TO RUN
  gcc main.c -o parking
  ./parking            (Windows: parking.exe)
  Keep parking.txt and history.txt in the same folder as the program.
  If they are deleted, the program creates them again when needed.

MENU
  1. Park a vehicle     - first free spot, duplicate check, time check
  2. Search a vehicle   - shows owner, type, spot, entry time
  3. Vehicle exit       - bill with total fee
  4. Parking status     - all 20 spots, taken / free
  5. Statistics         - cars, bikes, vehicles exited, total income
  6. Exit history       - every bill saved in history.txt
  7. Clear all data     - asks Y/N, then empties both files
  0. Exit

RATES
  Car Rs 50/hour, Bike Rs 20/hour, minimum 1 hour (extra minutes not charged)

INPUT NOTES
  Owner name must be one word (e.g. Ali).
  Vehicle numbers work in small or capital letters (khi-123 = KHI-123).
  Time is entered as HH MM in 24-hour format (e.g. 14 30).

RESTORE SAMPLE DATA
  Copy parking.txt and history.txt from backup_sample_data/ into the main folder.
