History = "history.txt"

def show_history():
    file = open(History, "r")
    lines = file.readlines()
    file.close()
    if len(lines) == 0:
        print("No history found")
    else:
        for line in reversed(lines):
            print(line.strip())

def clear_history():
    file = open(History, "w")
    file.close()
    print("History cleared!")

def save_history(equation, result):
    file = open(History, "a")
    file.write(equation + " = " + str(result) + "\n")
    file.close()

def calculator(user_input):
    parts = user_input.split()
    if len(parts) != 3:
        print("Invalid! Aisa likho: 8 + 8")
        return
    num1 = float(parts[0])
    op   = parts[1]
    num2 = float(parts[2])

    if op == '+':
        result = num1 + num2
    elif op == '-':
        result = num1 - num2
    elif op == '*':
        result = num1 * num2
    elif op == '/':
        if num2 != 0:
            result = num1 / num2
        else:
            print("Error: Zero se divide nahi kar sakte!")
            return
    else:
        print("Invalid operator! Sirf + - * / use karo")
        return

    if int(result) == result:
        result = int(result)

    print("Result:", result)
    save_history(user_input, result)

def main():
    while True:
        user_input = input("\nCalculation ya (history / clear / exit): ").strip().lower()

        if user_input == 'exit':
            print("Good bye!")
            break
        elif user_input == 'history':
            show_history()
        elif user_input == 'clear':
            clear_history()
        else:
            calculator(user_input)

main()
