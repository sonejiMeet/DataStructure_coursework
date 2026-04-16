#pragma once
#include <iostream>
#include "MB_Ring.h"

int main()
{
	MBRing<int, int> R1, R2, R3;
	cout << "Ring 1:" << endl;
	R1.insert(1, 1);
	R1.insert(11, 11);
	R1.insert(111, 111);
	R1.insert(1111, 1111);
	//cout << "Number of elements in R1: " << RResult1.size() << endl;
	R1.print();
	cout << endl;

	cout << "Ring 2:" << endl;
	//cout << "Number of elements in R2: " << RResult1.size() << endl;
	R2.insert(2, 2);
	R2.insert(22, 22);
	R2.insert(222, 222);
	R2.insert(2222, 2222);
	R2.print();
	cout << endl;

	cout << "Result1 Ring:" << endl;
	MBRing<int, int> Result1 = interleave(R1, R2, 3, 3);
	cout << "Number of elements in Result Ring: " << Result1.size() << endl << endl << endl;
	Result1.print();
	cout << endl;

	cout << "Result2 Ring:" << endl;
	MBRing<int, int> Result2;
	try
	{
		Result2 = interleave(R1, R3, 3, 3);
	}
	catch (invalid_interleave_parameters) { cout << "invalid_interleave_parameters exception found! Fix parameters!" << endl; }
	cout << "Number of elements in Result Ring: " << Result2.size() << endl << endl << endl;
	Result2.print();
	cout << endl;

	MBRing<int, int> Result3;
	Result3 = R1 + R2;
	cout << "op= / op+:" << endl;
	Result3.print();

	cout << "Result2 Ring:" << endl;
	MBRing<int, int> Result4;
	try
	{
		Result4 = interleave(R1, R2, 0, 3);
	}
	catch (invalid_interleave_parameters) { cout << "invalid_interleave_parameters exception found! Fix parameters!" << endl; }
	Result4.print();
	cout << endl;
}