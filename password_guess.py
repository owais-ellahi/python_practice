import random
easy_level=["appel","mango","chair","lamp","book"]
medium_level=["cycle","car","bike","tray","showcase"]
hard_level=["sofa","bench","cardboard","glass","genies"]
print("welcome to password guess game\n")
print("choose the difficulty level (easy,medium,hard)\n")
level=input("enter the level: ").lower()
if level=="easy":
    secret=random.choice(easy_level)
elif level=="medium":
    secret=random.choice(medium_level)
elif level=="hard":
    secret=random.choice(hard_level)
else:
    print("you choose invalid! it is default easy level\n")
    secret=random.choice(easy_level)

attempts=0
while True:
    guess=input("enter your guess: ").lower()
    attempts +=1
    if guess==secret:
        print(f"congratulation you guess it in {attempts} attempt")
        break
    hint=""
    for i in range (len(secret)):
        if i<len(guess) and guess[i]==secret[i]:
            hint +=guess[i]
        else:
            hint+="_"
    print("hint: ",hint)
print("game over")
