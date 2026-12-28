package task_2;

import java.util.ArrayList;

public class Customer {
  private String customerId;
  private String name;
  private String phoneNumber;
  private ArrayList<BankAccount> accounts;

  // Constructor without phone number
  public Customer(String customerId, String name) {
    this(customerId, name, "Not Provided");
  }

  // Overloaded constructor with phone number
  public Customer(String customerId, String name, String phoneNumber) {
    this.customerId = customerId;
    this.name = name;
    this.phoneNumber = phoneNumber;
    this.accounts = new ArrayList<>();
  }

  public String getCustomerId() {
    return customerId;
  }

  public String getName() {
    return name;
  }

  public String getPhoneNumber() {
    return phoneNumber;
  }

  public ArrayList<BankAccount> getAccounts() {
    return accounts;
  }

  public void setName(String name) {
    if (name != null && !name.trim().isEmpty()) {
      this.name = name.trim();
    }
  }

  public void setPhoneNumber(String phoneNumber) {
    if (phoneNumber != null && !phoneNumber.trim().isEmpty()) {
      this.phoneNumber = phoneNumber.trim();
    }
  }

  public void addAccount(BankAccount account) {
    if (account != null) {
      accounts.add(account);
    }
  }

  public void displayInfo() {
    System.out.println("================================");
    System.out.println("Customer ID : " + customerId);
    System.out.println("Name        : " + name);
    System.out.println("Phone       : " + phoneNumber);
    System.out.println("Accounts    : " + accounts.size());
    if (accounts.isEmpty()) {
      System.out.println("  (No accounts yet)");
    } else {
      for (BankAccount acc : accounts) {
        System.out.printf("  - %s (%s) | Balance: %.2f%n",
          acc.getAccountNumber(), acc.getAccountType(), acc.getBalance());
      }
    }
    System.out.println("================================");
  }
}
