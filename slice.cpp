#include <iostream>

int summer(int* arr, int count);

int main(){
	int arr[5]{1,2,3,4,5};
	int sum = summer(arr, 5);
	std::cout << "Sum:" << sum << std::endl;
}

int summer(int* arr, int count){
	int sum{};
	// Deliberate Mistake: Out of Bounds error.
	for(int i = 0; i < 6; i++){
		sum += arr[i];
	}
	return sum;
}
