# calculator_gui.py
import tkinter as tk
from tkinter import messagebox
import math

class CalculatorGUI:
    def __init__(self):
        self.window = tk.Tk()
        self.window.title("Advanced Calculator")
        self.window.geometry("300x450")
        self.window.resizable(False, False)
        
        self.expression = ""
        self.result_var = tk.StringVar()
        
        self.create_widgets()
        
    def create_widgets(self):
        # Display
        display_frame = tk.Frame(self.window, height=50)
        display_frame.pack(expand=True, fill="both")
        
        display = tk.Entry(display_frame, textvariable=self.result_var, 
                          font=('Arial', 20), justify='right', bd=10)
        display.pack(expand=True, fill="both")
        
        # Buttons
        buttons_frame = tk.Frame(self.window)
        buttons_frame.pack(expand=True, fill="both")
        
        # Button layout
        buttons = [
            '7', '8', '9', '/', 'C',
            '4', '5', '6', '*', '√',
            '1', '2', '3', '-', '^',
            '0', '.', '=', '+', 'CE'
        ]
        
        row, col = 0, 0
        for button in buttons:
            cmd = lambda x=button: self.click(x)
            btn = tk.Button(buttons_frame, text=button, font=('Arial', 14),
                          command=cmd, height=2, width=5)
            btn.grid(row=row, column=col, padx=2, pady=2)
            col += 1
            if col > 4:
                col = 0
                row += 1
    
    def click(self, key):
        if key == '=':
            try:
                self.expression = self.result_var.get()
                # Replace symbols for evaluation
                expression = self.expression.replace('^', '**')
                result = eval(expression)
                self.result_var.set(result)
                self.expression = str(result)
            except:
                messagebox.showerror("Error", "Invalid Expression!")
                self.result_var.set("Error")
                self.expression = ""
                
        elif key == 'C' or key == 'CE':
            self.result_var.set("")
            self.expression = ""
            
        elif key == '√':
            try:
                value = float(self.result_var.get())
                result = math.sqrt(value)
                self.result_var.set(result)
                self.expression = str(result)
            except:
                messagebox.showerror("Error", "Invalid Input!")
                
        else:
            self.expression = self.result_var.get()
            self.expression += key
            self.result_var.set(self.expression)
    
    def run(self):
        self.window.mainloop()

if __name__ == "__main__":
    app = CalculatorGUI()
    app.run()