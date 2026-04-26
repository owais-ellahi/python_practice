# num1=int(input("enter a number: "))
# if num1>=0:
#     print("number is positive")
# else:
#     print("number is odd") 

# age=int(input("enter your age: "))
# if   age>=1 & age<18 :
#     print("minor")
# elif age>=18:
#     print("adult")
# elif age>=60:
#     print("senior")
# else:
#     print("enter avlid age")

# num1=int(input("enter first number: "))
# op=input("enter operator: ")
# num2=int(input("enter second number: "))
# if op=='+':
#     print(num1+num2)
# elif op=='-':
#     print(num1-num2)
# else: 
#     print("invalid operator")

#loop practice

# total=0
# for i in range(1,101):
#     total =total+i
# print(total)

#factorial

# num=int(input("enter a number: "))
# for i in range(1,num):
#     num =num*i
# print(num)

#table

# table=int(input("enter a number of table: "))
# for i in range(1,11):
#     print(f"{table} x {i} = {table*i}")

#print even number

# num=int(input("enter a number: "))
# for i in range(1,num):
#     if i%2==0:
#         print(i)

#reverse counting

# total=0
# for i in range(10):
#     total=total-i
#     print(i)

#remove duplicate value 

# num=[1,2,2,3,4,5,6,6]
# unique=list(set(num))
# print(unique)

#sort and merg two list

# num1=[1,3,4,5,6]
# num2=[6,7,8,9,1]
# merge=num1+num2
# merge.sort()
# print(merge)

#get max marks

# student={
#     "owais":99,
#     "ahmad":90,
#     "amir":96,
# }
# maximum=max(student)
# print("name: ",maximum)
# print("marks:",student[maximum])

#get max for tuple

# num=(1,2,3,4,5)
# maximum=max(num)
# print(maximum)

#file handling practice

# file=open("file.txt","r")
# data=file.read()
# print(data)
 
#check owais in file is present or not

# file=open("file.txt","r")
# data=file.read()
# data=data.lower()
# if "owais" in data:
#     print("yes owais is present in file")
# else: 
#     print("owais is not present")

#create a new file

# file=open("myfile.txt","w")
# file.write("hello my name is owais\n")
# file.write("how about you")
# file.close()
# print("yes it done")

# file=open("myfile.txt", "r")
# for line in file:
#     print(line.strip())
# file.close()

#class and obj practice

# class student:
#     def __init__(self,name,marks):
#         self.name=name
#         self.marks=marks
#     def display(self):
#         print(f"name: {self.name}")
#         print(f"marks: {self.marks}")
# s1=student("ali",99)
# s2=student("ahmad",90)
# s1.display()
# s2.display()

# class bank_balance:
#     def __init__(self, name, balance):
#         self.name=name
#         self.balance=balance
#     def deposit(self,amount):
#         self.balance=self.balance+amount
#         print(f"current balance is : {amount}")

#     def withdraw(self,amount):
#         if amount>self.balance:
#             print("insufficiant balance")
#         else:
#             self.balance-=amount
#             print(f"your balance is: {self.balance}")
#     def show(self):
#         print(f"name: {self.balance}")
# acc=bank_balance("owais",10000)
# acc.show()
# acc.deposit(3000)
# acc.withdraw(1999)

#simple calculator

# class calculator:
#     def __init__(self,num1,num2):
#         self.num1=num1
#         self.num2=num2
#     def sum(self):
#         return self.num1 + self.num2
#     def minus(self):
#         return self.num1 - self.num2
    
# cal=calculator(10,5)
# print(cal.sum())
# print(cal.minus())

class animal:
    def __init__(self,name):
        self.name=name
class dog(animal):
    def speak(self):
        print(f"{self.name} is woof")
d=dog("tommy")
d.speak()

