package task_2;

import java.util.ArrayList;

public class Customer {
  private String customerId;
  private String name;
  private String phoneNumber;
  private ArrayList<BankAccount> accounts;

  public Customer(String customerId, String name) {
    this(customerId, name, "Not Provided");
  }

  public Customer(String customerId, String name, String phoneNumber) {
    this.customerId = customerId;
    this.name = name;
    this.phoneNumber = phoneNumber;
    this.accounts = new ArrayList<>();
  }

  String getCustomerId() {
    return this.customerId;
  }
  String getName() {
    return this.name;
  }
  String getPhoneNumber() {
    return this.phoneNumber;
  }
  ArrayList<BankAccount> getAccounts() {
    return this.accounts;
  }

  void setName(String name) {
    if (name != null && !name.trim().isEmpty()) {
      this.name = name.trim();
    }
  }

  void setPhoneNumber(String phoneNumber) {
    if (phoneNumber != null && !phoneNumber.trim().isEmpty()) {
      this.phoneNumber = phoneNumber.trim();
    }
  }

  void addAccount(BankAccount account) {
    if (account != null) {
      this.accounts.add(account);
    }
  }

  void displayInfo() {
    System.out.println("================================");
    System.out.println("Customer ID : " + this.customerId);
    System.out.println("Name        : " + this.name);
    System.out.println("Phone       : " + this.phoneNumber);
    System.out.println("Accounts    : " + this.accounts.size());
    if (this.accounts.isEmpty()) {
      System.out.println("  (No accounts yet)");
    } else {
      for (BankAccount acc : this.accounts) {
        System.out.printf("  - %s (%s) | Balance: %.2f%n",
          acc.getAccountNumber(), acc.getAccountType(), acc.getBalance());
      }
    }
    System.out.println("================================");
  }
}
