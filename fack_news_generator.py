import random

subjects = [
    "Babar Azam",
    "Shaheen Afridi",
    "Prime Minister",
    "Pakistan Team",
    "Karachi Police",
    "Punjab Government",
    "Pakistani Hackers",
    "Cricket Board"
]

actions = [
    "ne announcing kiya",
    "ne discover kiya",
    "ne win kar liya",
    "ne announce kiya",
    "ne arrest kar liya",
    "ne ban kar diya",
    "ne challenge kiya",
    "ne resign kar diya"
]

place_or_things = [
    "World Cup Trophy",
    "New Cricket Stadium",
    "Karachi Airport pe",
    "Parliament mein",
    "Lahore mein",
    "India ke khilaf",
    "Live Match mein",
    "Press Conference mein"
]
while True:
    subject=random.choice(subjects)
    action=random.choice(actions)
    place_or_thing=random.choice(place_or_things)
    headlines=f"\nbreaking news: {subject} {action} {place_or_thing} "
    print("\n"+headlines)
    scan=input("do you want to exit or not press (yes/no)").strip().lower()
    if(scan=="no"):
        break

print("thanks for using our fack breaking news app")