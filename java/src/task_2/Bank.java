package task_2;

import java.util.ArrayList;

public class Bank {
  private ArrayList<Customer> customers;
  private ArrayList<BankAccount> accounts;

  public Bank() {
    customers = new ArrayList<>();
    accounts = new ArrayList<>();
  }

  public Customer findCustomerById(String customerId) {
    for (Customer c : customers) {
      if (c.getCustomerId().equalsIgnoreCase(customerId)) {
        return c;
      }
    }
    return null;
  }

  public BankAccount findAccountByNumber(String accountNumber) {
    for (BankAccount a : accounts) {
      if (a.getAccountNumber().equalsIgnoreCase(accountNumber)) {
        return a;
      }
    }
    return null;
  }

  public boolean addCustomer(Customer customer) {
    if (customer == null || findCustomerById(customer.getCustomerId()) != null) {
      return false;
    }
    customers.add(customer);
    return true;
  }

  public boolean addAccount(BankAccount account) {
    if (account == null || findAccountByNumber(account.getAccountNumber()) != null) {
      return false;
    }
    accounts.add(account);
    account.getOwner().addAccount(account);
    return true;
  }

  public void displayAllCustomers() {
    if (customers.isEmpty()) {
      System.out.println("No customers registered yet.");
      return;
    }
    for (Customer c : customers) {
      c.displayInfo();
    }
  }

  public ArrayList<Customer> getCustomers() {
    return customers;
  }

  public ArrayList<BankAccount> getAccounts() {
    return accounts;
  }
}
