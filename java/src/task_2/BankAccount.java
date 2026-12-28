package task_2;

import java.util.ArrayList;

public abstract class BankAccount {
  private String accountNumber;
  private double balance;
  private Customer owner;
  private ArrayList<Transaction> transactions;

  public BankAccount(String accountNumber, Customer owner) {
    this(accountNumber, owner, 0.0);
  }

  public BankAccount(String accountNumber, Customer owner, double initialBalance) {
    this.accountNumber = accountNumber;
    this.owner = owner;
    this.balance = initialBalance >= 0 ? initialBalance : 0.0;
    this.transactions = new ArrayList<>();

    if (this.balance > 0) {
      addTransaction("Initial Deposit", this.balance);
    }
  }

  String getAccountNumber() {
    return this.accountNumber;
  }

  double getBalance() {
    return this.balance;
  }

  Customer getOwner() {
    return this.owner;
  }

  ArrayList<Transaction> getTransactions() {
    return this.transactions;
  }

  protected void setBalance(double balance) {
    this.balance = balance;
  }

  protected void addTransaction(String type, double amount) {
    this.transactions.add(new Transaction(type, amount));
  }

  public boolean deposit(double amount) {
    return this.deposit(amount, "Deposit");
  }

  public boolean deposit(double amount, String note) {
    if (amount <= 0) {
      System.out.println("Deposit amount must be greater than zero.");
      return false;
    }
    this.balance += amount;
    this.addTransaction(note, amount);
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

  public abstract String getAccountType();

  public abstract boolean canWithdraw(double amount);

  public abstract boolean withdraw(double amount);

  public void displayDetails() {
    System.out.println("--------------------------------");
    System.out.println("Account Number : " + this.accountNumber);
    System.out.println("Account Type   : " + getAccountType());
    System.out.println("Owner          : " + this.owner.getName() + " (ID: " + this.owner.getCustomerId() + ")");
    System.out.printf("Balance        : %.2f%n", this.balance);
  }

  public void displayTransactionHistory() {
    System.out.println("\n--- Transaction History for Account " + this.accountNumber + " ---");
    if (this.transactions.isEmpty()) {
      System.out.println("No transactions found for this account.");
      return;
    }
    for (Transaction t : this.transactions) {
      System.out.println(t);
    }
  }
}
