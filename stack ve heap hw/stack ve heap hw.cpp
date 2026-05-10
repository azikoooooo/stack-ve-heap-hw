#include <iostream>
using namespace std;

int* yaddaAyir(int say) {
	if (say <= 0) return nullptr;
	return new int[say];
}

void randomYaz(int* arr, int say, int minimum, int maksimum) {
	if (arr == nullptr || say <= 0) return;

	for (int i = 0; i < say; i++) {
		*(arr + i) = rand() % (maksimum - minimum + 1) + minimum;
	}
}

void goster(int* arr, int say) {
	if (arr == nullptr || say <= 0) {
		cout << "Massiv bosdur!" << endl;
		return;
	}

	for (int i = 0; i < say; i++) {
		cout << *(arr + i) << " ";
	}

	cout << endl;
}

void temizle(int*& arr) {
	if (arr != nullptr) {
		delete[] arr;
		arr = nullptr;
	}
}

int* sonaArtir(int* arr, int& say, int qiymet) {
	if (say < 0) return arr;

	int yeniSay = say + 1;
	int* yeniArr = new int[yeniSay];

	if (arr != nullptr) {
		for (int i = 0; i < say; i++) {
			*(yeniArr + i) = *(arr + i);
		}

		delete[] arr;
	}

	*(yeniArr + say) = qiymet;

	say = yeniSay;

	return yeniArr;
}

int* arayaElaveEt(int* arr, int& say, int index, int qiymet) {
	if (say < 0 || index < 0 || index > say) return arr;

	int yeniSay = say + 1;
	int* yeniArr = new int[yeniSay];

	if (arr != nullptr) {

		for (int i = 0; i < index; i++) {
			*(yeniArr + i) = *(arr + i);
		}

		*(yeniArr + index) = qiymet;

		for (int i = index; i < say; i++) {
			*(yeniArr + i + 1) = *(arr + i);
		}

		delete[] arr;
	}

	say = yeniSay;

	return yeniArr;
}

int* indeksSil(int* arr, int& say, int index) {
	if (arr == nullptr || say <= 0 || index < 0 || index >= say) return arr;

	int yeniSay = say - 1;

	if (yeniSay == 0) {
		delete[] arr;
		say = 0;
		return nullptr;
	}

	int* yeniArr = new int[yeniSay];

	for (int i = 0; i < index; i++) {
		*(yeniArr + i) = *(arr + i);
	}

	for (int i = index + 1; i < say; i++) {
		*(yeniArr + i - 1) = *(arr + i);
	}

	delete[] arr;

	say = yeniSay;

	return yeniArr;
}

int* blokArtir(int* arr, int& say, int* parca, int parcaSay) {
	if (parca == nullptr || parcaSay <= 0) return arr;

	int yeniSay = say + parcaSay;

	int* yeniArr = new int[yeniSay];

	if (arr != nullptr) {

		for (int i = 0; i < say; i++) {
			*(yeniArr + i) = *(arr + i);
		}

		delete[] arr;
	}

	for (int i = 0; i < parcaSay; i++) {
		*(yeniArr + say + i) = *(parca + i);
	}

	say = yeniSay;

	return yeniArr;
}

int main() {

	srand(time(0));

	int say;

	cout << "Massivin ilkin olcusunu daxil edin: ";
	cin >> say;

	int* arr = yaddaAyir(say);

	if (arr != nullptr || say == 0) {

		int minimum, maksimum;

		cout << "Random ucun min ve max deyerleri daxil edin: ";
		cin >> minimum >> maksimum;

		randomYaz(arr, say, minimum, maksimum);

		cout << "Massiv: ";
		goster(arr, say);

		int eded;

		cout << "Sona elave edilecek ededi daxil edin: ";
		cin >> eded;

		arr = sonaArtir(arr, say, eded);

		cout << "Yeni massiv: ";
		goster(arr, say);

		int index, qiymet;

		cout << "Indeks ve elave edilecek eded: ";
		cin >> index >> qiymet;

		arr = arayaElaveEt(arr, say, index, qiymet);

		goster(arr, say);

		int silIndex;

		cout << "Silmek istediyiniz indeksi daxil edin: ";
		cin >> silIndex;

		arr = indeksSil(arr, say, silIndex);

		goster(arr, say);

		int parcaSay;

		cout << "Sona elave edilecek blokun olcusunu daxil edin: ";
		cin >> parcaSay;

		int* parca = new int[parcaSay];

		cout << "Blokun elementlerini daxil edin: ";

		for (int i = 0; i < parcaSay; i++) {
			cin >> *(parca + i);
		}

		arr = blokArtir(arr, say, parca, parcaSay);

		goster(arr, say);

		delete[] parca;
	}

	temizle(arr);

	return 0;
}