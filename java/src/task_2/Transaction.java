package task_2;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;

public class Transaction {
  private String type;
  private double amount;
  private String date;

  // Constructor that automatically sets the current date and time
  public Transaction(String type, double amount) {
    this.type = type;
    this.amount = amount;
    DateTimeFormatter formatter = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");
    this.date = LocalDateTime.now().format(formatter);
  }

  // Overloaded constructor that accepts a custom date
  public Transaction(String type, double amount, String date) {
    this.type = type;
    this.amount = amount;
    this.date = date;
  }

  public String getType() {
    return type;
  }

  public double getAmount() {
    return amount;
  }

  public String getDate() {
    return date;
  }

  @Override
  public String toString() {
    return String.format("[%s] %-22s Amount: %.2f", date, type, amount);
  }
}
