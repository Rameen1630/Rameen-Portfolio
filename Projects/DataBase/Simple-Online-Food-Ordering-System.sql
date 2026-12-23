-- ==========================================================
          -- ONLINE FOOD ORDERING SYSTEM 
-- ==========================================================

USE OnlineFoodOrderingSystem;
GO

IF OBJECT_ID('Payments', 'U') IS NOT NULL DROP TABLE Payments;
IF OBJECT_ID('OrderDetails', 'U') IS NOT NULL DROP TABLE OrderDetails;
IF OBJECT_ID('Orders', 'U') IS NOT NULL DROP TABLE Orders;
IF OBJECT_ID('MenuItems', 'U') IS NOT NULL DROP TABLE MenuItems;
IF OBJECT_ID('Restaurants', 'U') IS NOT NULL DROP TABLE Restaurants;
IF OBJECT_ID('Customers', 'U') IS NOT NULL DROP TABLE Customers;
GO

CREATE TABLE Customers (
    CustomerID INT IDENTITY(1,1) PRIMARY KEY,
    CustomerName VARCHAR(50) NOT NULL,
    Email VARCHAR(50) UNIQUE NOT NULL,
    Phone VARCHAR(15) NOT NULL,
    Address VARCHAR(100) NOT NULL
);

CREATE TABLE Restaurants (
    RestaurantID INT IDENTITY(1,1) PRIMARY KEY,
    RestaurantName VARCHAR(50) NOT NULL,
    Location VARCHAR(100) NOT NULL,
    ContactNumber VARCHAR(15) NOT NULL
);

CREATE TABLE MenuItems (
    ItemID INT IDENTITY(1,1) PRIMARY KEY,
    RestaurantID INT,
    ItemName VARCHAR(50) NOT NULL,
    Price DECIMAL(10,2) NOT NULL,
    CONSTRAINT chk_Price CHECK (Price > 0), 
    CONSTRAINT fk_ThRestaurant FOREIGN KEY (RestaurantID) REFERENCES Restaurants(RestaurantID)
);

CREATE TABLE Orders (
    OrderID INT IDENTITY(1,1) PRIMARY KEY,
    CustomerID INT,
    OrderDate DATE NOT NULL,
    TotalAmount DECIMAL(10,2) NOT NULL,
    CONSTRAINT chk_TotalAmount CHECK (TotalAmount > 0),
    CONSTRAINT fk_ThCustomer FOREIGN KEY (CustomerID) REFERENCES Customers(CustomerID)
);

CREATE TABLE OrderDetails (
    OrderDetailID INT IDENTITY(1,1) PRIMARY KEY,
    OrderID INT,
    ItemID INT,
    Quantity INT NOT NULL,
    CONSTRAINT chk_Quantity CHECK (Quantity >= 1),
    CONSTRAINT fk_ThOrder FOREIGN KEY (OrderID) REFERENCES Orders(OrderID),
    CONSTRAINT fk_ThItem FOREIGN KEY (ItemID) REFERENCES MenuItems(ItemID)
);

CREATE TABLE Payments (
    PaymentID INT IDENTITY(1,1) PRIMARY KEY,
    OrderID INT,
    PaymentMethod VARCHAR(30) NOT NULL,
    PaymentStatus VARCHAR(20) NOT NULL,
    CONSTRAINT fk_ThPaymentOrder FOREIGN KEY (OrderID) REFERENCES Orders(OrderID)
);
GO

-- 2. DATA INSERTION
INSERT INTO Customers (CustomerName, Email, Phone, Address) VALUES
('Ali Raza','ali@gmail.com','03001234567','Lahore'),
('Ayesha Khan','ayesha@gmail.com','03111234567','Islamabad'),
('Ahmed Malik','ahmed@gmail.com','03221234567','Faisalabad'),
('Fatima Noor','fatima@gmail.com','03331234567','Karachi'),
('Usman Tariq','usman@gmail.com','03441234567','Multan'),
('Eshmal','eshmal@gmail.com','03551234567','Lahore'),
('Sumaiya','sumaiya@gmail.com','03661234567','Islamabad'),
('Tayyaba','tayyaba@gmail.com','03771234567','Karachi'),
('Rameen','rameen@gmail.com','03881234567','Lahore');

INSERT INTO Restaurants (RestaurantName, Location, ContactNumber) VALUES
('Pizza Point','Lahore','0421111111'),
('Burger Hub','Islamabad','0512222222'),
('Food Street','Karachi','0213333333');

INSERT INTO MenuItems (RestaurantID, ItemName, Price) VALUES
(1,'Chicken Pizza',1200),
(1,'Fajita Pizza',1400),
(1,'Garlic Bread',450),
(1,'Cheese Pizza',1100),
(1,'Soft Drink 1L',180),
(2,'Zinger Burger',650),
(2,'Beef Burger',850),
(2,'French Fries',300),
(2,'Chicken Shawarma',350),
(2,'Molten Lava Cake',550),
(3,'Chicken Biryani',450),
(3,'BBQ Platter',1800),
(3,'Chicken Karahi',1600),
(3,'Seekh Kabab Roll',280),
(3,'Mutton Karahi',2400);

INSERT INTO Orders (CustomerID, OrderDate, TotalAmount) VALUES
(1,'2026-01-10',1650),
(2,'2026-01-12',850),
(3,'2026-01-15',1800),
(4,'2026-01-18',1400),
(5,'2026-01-20',2250),
(6,'2026-01-22',1380),
(7,'2026-01-24',1200),
(8,'2026-01-25',2400),
(9,'2026-01-26',950);

INSERT INTO OrderDetails (OrderID, ItemID, Quantity) VALUES
(1,1,1),(1,3,1),
(2,5,1),
(3,12,1),
(4,2,1),
(5,11,1),(5,13,1),
(6,9,1),(6,10,1),(6,5,1),
(7,4,1),
(8,15,1),
(9,6,1),(9,8,1);

INSERT INTO Payments (OrderID, PaymentMethod, PaymentStatus) VALUES
(1,'Cash','Paid'),
(2,'Card','Paid'),
(3,'JazzCash','Paid'),
(4,'Cash','Pending'),
(5,'Easypaisa','Paid'),
(6,'Card','Paid'),
(7,'Cash','Paid'),
(8,'Easypaisa','Pending'),
(9,'JazzCash','Paid');
GO

-- 3. DISPLAY TABLES TO VERIFY OUTCOMES
SELECT * FROM Customers;
SELECT * FROM Restaurants;
SELECT * FROM MenuItems;
SELECT * FROM Orders;
SELECT * FROM OrderDetails;
SELECT * FROM Payments;
GO