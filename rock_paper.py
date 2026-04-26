import random
word=["rock","paper","secissor"]
computer_choice=random.choice(word)
player=input("enter your choice: ")
if player == computer_choice:
        print("It's a tie!")
elif (player == "rock" and computer_choice == "scissor") or \
         (player == "paper" and computer_choice == "rock") or \
         (player == "scissor" and computer_choice == "paper"):
        print("You win this match!")
else:
        print("Computer wins this match!")