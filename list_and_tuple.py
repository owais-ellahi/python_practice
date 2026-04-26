#lis=("apple","mango",23,40)
#print(lis[0])

#lst=[10,20,30,40]
#total=0
#for i in lst:
#    total +=i
#    print(total)

#lst=[]
#for i in range (5):

#    num=int(input("enter a number"))
#    lst.append(num)
#print(lst)

#lis=[10,20,30,40,50]
#largest=lis[0]
#for i in lis:
#    if i>largest:
#        largest=i

#print("largest is :",largest)

#lis=[1,3,4,5,6,7,8]
#even=0
#odd=0
#for i in lis:
#    if i %2==0:
#        even +=1
#    else:
#        odd +=1
#print("even :",even)
#print("odd : ",odd)

#t=(10,20,30,40)
#print(t)

#it show how many time has number or something in the tuple
#t=(2,3,4,5,6,7)
#print(t.count(2))

#t=(10,20,304,50)
#print(max(t))
#print(min(t))

#it convert the tuple into list
#t=(1,23,4,5,6)
#lst=list(t)
#print(lst)

#t=(20,30,20,34,45)
#num=int(input("enter a number: "))
#if num in t:
#    print("found")
#else:
#    print("not found")



lst = [10, 20, 4, 45, 99]

# Initialize largest and second largest
largest = second_largest = lst[0]  # start with the first element

for num in lst:
    if num > largest:
        second_largest = largest
        largest = num
    elif num > second_largest and num != largest:
        second_largest = num

print("Second largest number is:", second_largest)
