package task_2;

import java.util.Scanner;

public class Main {
  private static Scanner scanner = new Scanner(System.in);
  private static Bank bank = new Bank();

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
          System.out.println("Exiting Bank Management System. Goodbye!");
          break;
        default:
          System.out.println("Invalid choice. Please select a valid option.");
      }
    } while (choice != 0);

    scanner.close();
  }

  private static void printMenu() {
    System.out.println("\n=== Advanced Bank Management System ===");
    System.out.println("1. Create New Customer");
    System.out.println("2. Create Bank Account");
    System.out.println("3. Deposit Money");
    System.out.println("4. Withdraw Money");
    System.out.println("5. Transfer Money");
    System.out.println("6. Search Account & Display Details");
    System.out.println("7. Display Transaction History");
    System.out.println("8. Display Customer Information");
    System.out.println("9. Display All Customers");
    System.out.println("0. Exit");
  }

  private static void createCustomer() {
    System.out.println("\n-- Create New Customer --");
    String id = readNonEmptyString("Enter Customer ID: ");
    if (bank.findCustomerById(id) != null) {
      System.out.println("A customer with this ID already exists.");
      return;
    }
    String name = readNonEmptyString("Enter Customer Name: ");
    String phone = readNonEmptyString("Enter Phone Number: ");

    Customer customer = new Customer(id, name, phone);
    bank.addCustomer(customer);
    System.out.println("Customer created successfully.");
  }

  private static void createAccount() {
    System.out.println("\n-- Create Bank Account --");
    String customerId = readNonEmptyString("Enter Customer ID: ");
    Customer owner = bank.findCustomerById(customerId);
    if (owner == null) {
      System.out.println("Customer not found. Create the customer first.");
      return;
    }

    String accNumber = readNonEmptyString("Enter Account Number: ");
    if (bank.findAccountByNumber(accNumber) != null) {
      System.out.println("An account with this number already exists.");
      return;
    }

    System.out.println("Select Account Type:");
    System.out.println("1. Savings Account");
    System.out.println("2. Current Account");
    int typeChoice = readInt("Enter choice (1 or 2): ");

    if (typeChoice != 1 && typeChoice != 2) {
      System.out.println("Invalid account type selected.");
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
    System.out.println(account.getAccountType() + " created successfully.");
  }

  private static void depositMoney() {
    System.out.println("\n-- Deposit Money --");
    String accNumber = readNonEmptyString("Enter Account Number: ");
    BankAccount account = bank.findAccountByNumber(accNumber);
    if (account == null) {
      System.out.println("Account not found.");
      return;
    }

    double amount = readPositiveDouble("Enter amount to deposit: ");
    if (account.deposit(amount)) {
      System.out.printf("Deposit successful. New balance: %.2f%n", account.getBalance());
    }
  }

  private static void withdrawMoney() {
    System.out.println("\n-- Withdraw Money --");
    String accNumber = readNonEmptyString("Enter Account Number: ");
    BankAccount account = bank.findAccountByNumber(accNumber);
    if (account == null) {
      System.out.println("Account not found.");
      return;
    }

    double amount = readPositiveDouble("Enter amount to withdraw: ");
    if (account.withdraw(amount)) {
      System.out.printf("Withdrawal successful. New balance: %.2f%n", account.getBalance());
    }
  }

  private static void transferMoney() {
    System.out.println("\n-- Transfer Money --");
    String fromNum = readNonEmptyString("Enter Source Account Number: ");
    BankAccount fromAccount = bank.findAccountByNumber(fromNum);
    if (fromAccount == null) {
      System.out.println("Source account not found.");
      return;
    }

    String toNum = readNonEmptyString("Enter Target Account Number: ");
    BankAccount toAccount = bank.findAccountByNumber(toNum);
    if (toAccount == null) {
      System.out.println("Target account not found.");
      return;
    }

    double amount = readPositiveDouble("Enter amount to transfer: ");
    if (fromAccount.transfer(toAccount, amount)) {
      System.out.printf("Transfer successful. New source balance: %.2f%n", fromAccount.getBalance());
    }
  }

  private static void searchAccount() {
    System.out.println("\n-- Search Account --");
    String accNumber = readNonEmptyString("Enter Account Number: ");
    BankAccount account = bank.findAccountByNumber(accNumber);
    if (account == null) {
      System.out.println("Account not found.");
      return;
    }
    account.displayDetails();
  }

  private static void showTransactionHistory() {
    System.out.println("\n-- Transaction History --");
    String accNumber = readNonEmptyString("Enter Account Number: ");
    BankAccount account = bank.findAccountByNumber(accNumber);
    if (account == null) {
      System.out.println("Account not found.");
      return;
    }
    account.displayTransactionHistory();
  }

  private static void showCustomerInfo() {
    System.out.println("\n-- Customer Information --");
    String customerId = readNonEmptyString("Enter Customer ID: ");
    Customer customer = bank.findCustomerById(customerId);
    if (customer == null) {
      System.out.println("Customer not found.");
      return;
    }
    customer.displayInfo();
  }

  // Input validation helpers
  private static String readNonEmptyString(String prompt) {
    while (true) {
      System.out.print(prompt);
      String input = scanner.nextLine().trim();
      if (!input.isEmpty()) {
        return input;
      }
      System.out.println("Input cannot be empty. Please try again.");
    }
  }

  private static int readInt(String prompt) {
    while (true) {
      System.out.print(prompt);
      String input = scanner.nextLine().trim();
      try {
        return Integer.parseInt(input);
      } catch (NumberFormatException e) {
        System.out.println("Please enter a valid whole number.");
      }
    }
  }

  private static double readPositiveDouble(String prompt) {
    while (true) {
      double value = readDouble(prompt);
      if (value > 0) {
        return value;
      }
      System.out.println("Value must be greater than zero.");
    }
  }

  private static double readNonNegativeDouble(String prompt) {
    while (true) {
      double value = readDouble(prompt);
      if (value >= 0) {
        return value;
      }
      System.out.println("Value cannot be negative.");
    }
  }

  private static double readDouble(String prompt) {
    while (true) {
      System.out.print(prompt);
      String input = scanner.nextLine().trim();
      try {
        return Double.parseDouble(input);
      } catch (NumberFormatException e) {
        System.out.println("Please enter a valid number.");
      }
    }
  }
}
