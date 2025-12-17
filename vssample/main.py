import math_operations
from geometry.shapes import circle
from geometry.operations import circle_area
result1=math_operations.add(5,3)
result2=math_operations.multiple(3,5)

my_circle=circle(5)
circle_area_result=circle_area(my_circle)
print(f"the result of addition is{result1} and the result of multipe is {result2}")
print(f"Circle Area: {circle_area_result}")
