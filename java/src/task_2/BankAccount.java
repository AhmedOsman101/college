package task_2;

import java.util.ArrayList;

public abstract class BankAccount {
  private String accountNumber;
  private double balance;
  private Customer owner;
  private ArrayList<Transaction> transactions;

  // Constructor with default starting balance of 0.0
  public BankAccount(String accountNumber, Customer owner) {
    this(accountNumber, owner, 0.0);
  }

  // Overloaded constructor with initial balance
  public BankAccount(String accountNumber, Customer owner, double initialBalance) {
    this.accountNumber = accountNumber;
    this.owner = owner;
    this.balance = initialBalance >= 0 ? initialBalance : 0.0;
    this.transactions = new ArrayList<>();

    if (this.balance > 0) {
      addTransaction("Initial Deposit", this.balance);
    }
  }

  public String getAccountNumber() {
    return accountNumber;
  }

  public double getBalance() {
    return balance;
  }

  public Customer getOwner() {
    return owner;
  }

  public ArrayList<Transaction> getTransactions() {
    return transactions;
  }

  // Protected so subclasses can safely update balance
  protected void setBalance(double balance) {
    this.balance = balance;
  }

  protected void addTransaction(String type, double amount) {
    transactions.add(new Transaction(type, amount));
  }

  // Method Overloading: deposit without note
  public boolean deposit(double amount) {
    return deposit(amount, "Deposit");
  }

  // Method Overloading: deposit with custom note/type
  public boolean deposit(double amount, String note) {
    if (amount <= 0) {
      System.out.println("Deposit amount must be greater than zero.");
      return false;
    }
    balance += amount;
    addTransaction(note, amount);
    return true;
  }

  public boolean transfer(BankAccount target, double amount) {
    if (target == null) {
      System.out.println("Target account not found.");
      return false;
    }
    if (this.accountNumber.equals(target.getAccountNumber())) {
      System.out.println("Cannot transfer to the same account.");
      return false;
    }
    if (amount <= 0) {
      System.out.println("Transfer amount must be greater than zero.");
      return false;
    }
    if (!canWithdraw(amount)) {
      System.out.println("Insufficient balance for transfer.");
      return false;
    }

    this.balance -= amount;
    this.addTransaction("Transfer Out", amount);

    target.balance += amount;
    target.addTransaction("Transfer In", amount);
    return true;
  }

  // Abstract methods to be implemented by subclasses
  public abstract String getAccountType();

  public abstract boolean canWithdraw(double amount);

  public abstract boolean withdraw(double amount);

  public void displayDetails() {
    System.out.println("--------------------------------");
    System.out.println("Account Number : " + accountNumber);
    System.out.println("Account Type   : " + getAccountType());
    System.out.println("Owner          : " + owner.getName() + " (ID: " + owner.getCustomerId() + ")");
    System.out.printf("Balance        : %.2f%n", balance);
  }

  public void displayTransactionHistory() {
    System.out.println("\n--- Transaction History for Account " + accountNumber + " ---");
    if (transactions.isEmpty()) {
      System.out.println("No transactions found for this account.");
      return;
    }
    for (Transaction t : transactions) {
      System.out.println(t);
    }
  }
}
