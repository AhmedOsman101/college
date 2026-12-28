package task_2;

import java.util.ArrayList;

public class Bank {
  private ArrayList<Customer> customers;
  private ArrayList<BankAccount> accounts;

  public Bank() {
    this.customers = new ArrayList<>();
    this.accounts = new ArrayList<>();
  }

  Customer findCustomerById(String customerId) {
    for (Customer c : this.customers) {
      if (c.getCustomerId().equalsIgnoreCase(customerId)) {
        return c;
      }
    }
    return null;
  }

  BankAccount findAccountByNumber(String accountNumber) {
    for (BankAccount a : this.accounts) {
      if (a.getAccountNumber().equalsIgnoreCase(accountNumber)) {
        return a;
      }
    }
    return null;
  }

  boolean addCustomer(Customer customer) {
    if (customer == null || findCustomerById(customer.getCustomerId()) != null) {
      return false;
    }
    this.customers.add(customer);
    return true;
  }

  boolean addAccount(BankAccount account) {
    if (account == null || findAccountByNumber(account.getAccountNumber()) != null) {
      return false;
    }
    this.accounts.add(account);
    account.getOwner().addAccount(account);
    return true;
  }

  void displayAllCustomers() {
    if (this.customers.isEmpty()) {
      System.out.println("No customers registered yet.");
      return;
    }
    for (Customer c : this.customers) {
      c.displayInfo();
    }
  }

  ArrayList<Customer> getCustomers() {
    return this.customers;
  }

  ArrayList<BankAccount> getAccounts() {
    return this.accounts;
  }
}
