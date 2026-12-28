package task_2;

public class CurrentAccount extends BankAccount {
  private double overdraftLimit;

  // Constructor with default overdraft limit of 0.0
  public CurrentAccount(String accountNumber, Customer owner, double initialBalance) {
    this(accountNumber, owner, initialBalance, 0.0);
  }

  // Overloaded constructor with custom overdraft limit
  public CurrentAccount(String accountNumber, Customer owner, double initialBalance, double overdraftLimit) {
    super(accountNumber, owner, initialBalance);
    this.overdraftLimit = overdraftLimit >= 0 ? overdraftLimit : 0.0;
  }

  public double getOverdraftLimit() {
    return overdraftLimit;
  }

  public void setOverdraftLimit(double overdraftLimit) {
    if (overdraftLimit >= 0) {
      this.overdraftLimit = overdraftLimit;
    }
  }

  @Override
  public String getAccountType() {
    return "Current Account";
  }

  @Override
  public boolean canWithdraw(double amount) {
    return amount > 0 && amount <= (getBalance() + overdraftLimit);
  }

  @Override
  public boolean withdraw(double amount) {
    if (amount <= 0) {
      System.out.println("Withdrawal amount must be greater than zero.");
      return false;
    }
    if (!canWithdraw(amount)) {
      System.out.println("Insufficient balance (exceeds overdraft limit).");
      return false;
    }
    setBalance(getBalance() - amount);
    addTransaction("Withdrawal", amount);
    return true;
  }

  @Override
  public void displayDetails() {
    super.displayDetails();
    System.out.printf("Overdraft Limit: %.2f%n", overdraftLimit);
    System.out.println("--------------------------------");
  }
}
