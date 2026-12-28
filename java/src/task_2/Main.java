package task_2;

import java.io.PrintStream;
import java.util.Scanner;

public class Main {
  // `static final` defines a constant value
  static final Scanner stdin = new Scanner(System.in);
  static final PrintStream stdout = System.out;
  static final PrintStream stderr = System.err;

  static Bank bank = new Bank();

  public static void main(String[] args) {
    int choice;
    do {
      printMenu();
      choice = readInt("Enter your choice: ");

      switch (choice) {
        case 1:
          createCustomer();
          break;
        case 2:
          createAccount();
          break;
        case 3:
          depositMoney();
          break;
        case 4:
          withdrawMoney();
          break;
        case 5:
          transferMoney();
          break;
        case 6:
          searchAccount();
          break;
        case 7:
          showTransactionHistory();
          break;
        case 8:
          showCustomerInfo();
          break;
        case 9:
          bank.displayAllCustomers();
          break;
        case 0:
          stdout.println("Exiting Bank Management System. Goodbye!");
          break;
        default:
          stdout.println("Invalid choice. Please select a valid option.");
      }
    } while (choice != 0);

    stdin.close();
  }

  static void printMenu() {
    stdout.println("\n=== Advanced Bank Management System ===");
    stdout.println("1. Create New Customer");
    stdout.println("2. Create Bank Account");
    stdout.println("3. Deposit Money");
    stdout.println("4. Withdraw Money");
    stdout.println("5. Transfer Money");
    stdout.println("6. Search Account & Display Details");
    stdout.println("7. Display Transaction History");
    stdout.println("8. Display Customer Information");
    stdout.println("9. Display All Customers");
    stdout.println("0. Exit");
  }

  static void createCustomer() {
    stdout.println("\n-- Create New Customer --");
    String id = readNonEmptyString("Enter Customer ID: ");
    if (bank.findCustomerById(id) != null) {
      stdout.println("A customer with this ID already exists.");
      return;
    }
    String name = readNonEmptyString("Enter Customer Name: ");
    String phone = readNonEmptyString("Enter Phone Number: ");

    Customer customer = new Customer(id, name, phone);
    bank.addCustomer(customer);
    stdout.println("Customer created successfully.");
  }

  static void createAccount() {
    stdout.println("\n-- Create Bank Account --");
    String customerId = readNonEmptyString("Enter Customer ID: ");
    Customer owner = bank.findCustomerById(customerId);
    if (owner == null) {
      stdout.println("Customer not found. Create the customer first.");
      return;
    }

    String accNumber = readNonEmptyString("Enter Account Number: ");
    if (bank.findAccountByNumber(accNumber) != null) {
      stdout.println("An account with this number already exists.");
      return;
    }

    stdout.println("Select Account Type:");
    stdout.println("1. Savings Account");
    stdout.println("2. Current Account");
    int typeChoice = readInt("Enter choice (1 or 2): ");

    if (typeChoice != 1 && typeChoice != 2) {
      stdout.println("Invalid account type selected.");
      return;
    }

    double initialBalance = readNonNegativeDouble("Enter Initial Balance: ");
    BankAccount account;

    if (typeChoice == 1) {
      double interestRate = readNonNegativeDouble("Enter Interest Rate (%) (e.g. 5): ");
      account = new SavingsAccount(accNumber, owner, initialBalance, interestRate);
    } else {
      double overdraftLimit = readNonNegativeDouble("Enter Overdraft Limit (0 for none): ");
      account = new CurrentAccount(accNumber, owner, initialBalance, overdraftLimit);
    }

    bank.addAccount(account);
    stdout.println(account.getAccountType() + " created successfully.");
  }

  static void depositMoney() {
    stdout.println("\n-- Deposit Money --");
    String accNumber = readNonEmptyString("Enter Account Number: ");
    BankAccount account = bank.findAccountByNumber(accNumber);
    if (account == null) {
      stdout.println("Account not found.");
      return;
    }

    double amount = readPositiveDouble("Enter amount to deposit: ");
    if (account.deposit(amount)) {
      stdout.printf("Deposit successful. New balance: %.2f%n", account.getBalance());
    }
  }

  static void withdrawMoney() {
    stdout.println("\n-- Withdraw Money --");
    String accNumber = readNonEmptyString("Enter Account Number: ");
    BankAccount account = bank.findAccountByNumber(accNumber);
    if (account == null) {
      stdout.println("Account not found.");
      return;
    }

    double amount = readPositiveDouble("Enter amount to withdraw: ");
    if (account.withdraw(amount)) {
      stdout.printf("Withdrawal successful. New balance: %.2f%n", account.getBalance());
    }
  }

  static void transferMoney() {
    stdout.println("\n-- Transfer Money --");
    String fromNum = readNonEmptyString("Enter Source Account Number: ");
    BankAccount fromAccount = bank.findAccountByNumber(fromNum);
    if (fromAccount == null) {
      stdout.println("Source account not found.");
      return;
    }

    String toNum = readNonEmptyString("Enter Target Account Number: ");
    BankAccount toAccount = bank.findAccountByNumber(toNum);
    if (toAccount == null) {
      stdout.println("Target account not found.");
      return;
    }

    double amount = readPositiveDouble("Enter amount to transfer: ");
    if (fromAccount.transfer(toAccount, amount)) {
      stdout.printf("Transfer successful. New source balance: %.2f%n", fromAccount.getBalance());
    }
  }

  static void searchAccount() {
    stdout.println("\n-- Search Account --");
    String accNumber = readNonEmptyString("Enter Account Number: ");
    BankAccount account = bank.findAccountByNumber(accNumber);
    if (account == null) {
      stdout.println("Account not found.");
      return;
    }
    account.displayDetails();
  }

  static void showTransactionHistory() {
    stdout.println("\n-- Transaction History --");
    String accNumber = readNonEmptyString("Enter Account Number: ");
    BankAccount account = bank.findAccountByNumber(accNumber);
    if (account == null) {
      stdout.println("Account not found.");
      return;
    }
    account.displayTransactionHistory();
  }

  static void showCustomerInfo() {
    stdout.println("\n-- Customer Information --");
    String customerId = readNonEmptyString("Enter Customer ID: ");
    Customer customer = bank.findCustomerById(customerId);
    if (customer == null) {
      stdout.println("Customer not found.");
      return;
    }
    customer.displayInfo();
  }

  // Input validation helpers
  static String readNonEmptyString(String prompt) {
    while (true) {
      stdout.print(prompt);
      String input = stdin.nextLine().trim();
      if (!input.isEmpty()) {
        return input;
      }
      stdout.println("Input cannot be empty. Please try again.");
    }
  }

  static int readInt(String prompt) {
    while (true) {
      stdout.print(prompt);
      String input = stdin.nextLine().trim();
      try {
        return Integer.parseInt(input);
      } catch (NumberFormatException e) {
        stdout.println("Please enter a valid whole number.");
      }
    }
  }

  static double readPositiveDouble(String prompt) {
    while (true) {
      double value = readDouble(prompt);
      if (value > 0) {
        return value;
      }
      stdout.println("Value must be greater than zero.");
    }
  }

  static double readNonNegativeDouble(String prompt) {
    while (true) {
      double value = readDouble(prompt);
      if (value >= 0) {
        return value;
      }
      stdout.println("Value cannot be negative.");
    }
  }

  static double readDouble(String prompt) {
    while (true) {
      stdout.print(prompt);
      String input = stdin.nextLine().trim();
      try {
        return Double.parseDouble(input);
      } catch (NumberFormatException e) {
        stdout.println("Please enter a valid number.");
      }
    }
  }
}
