#include <iostream>	// cout; cin; endl
#include <string> // string, getline, string(20(char(196))
#include <vector> //vector<Product>, push_back, erase(видаляє вибраний елемент)
#include <fstream> // працює з файлами (ifstream- зчитування , ofstream- запис) 
#include <iomanip> // setw
#include <stdexcept> // виняткі передбачені програмою(стандартні)

using namespace std;

enum CategoriesProduct {
	NoneProduct,
	Dairy,       // Молочні продукти
	Bakery,      // Хлібобулочні вироби
	Meat,        // М'ясо
	Seafood,     // Морепродукти
	Vegetables,  // Овочі
	Fruits,      // Фрукти
	Cereals,     // Крупи
	CannedGoods, // Консервація
	Sauces,      // Соуси
	FrozenFoods, // Заморожені продукти
	ReadyMeals,  // Готові страви
	Sweets,      // Солодощі
	Nuts,        // Горіхи
	Snacks,      // Снеки
	Drinks       // Напої
};		 
enum CategoriesGoods {
	NoneGoods,
	HOUSEHOLD_CHEMICALS, // Побутова хімія
	TEXTILES,            // Текстиль
	COSMETICS,           // Косметика
	HYGIENE,             // Гігієна
	TABLEWARE,           // Посуд 
	HOUSEHOLD_GOODS,     // Господарські товари
	DECOR,               // Декор
	FURNITURE,           // Меблі
	ELECTRONICS,         // Електроніка
	APPLIANCES,          // Побутова техніка
	TOOLS,               // Інструменти
	AUTO_GOODS,          // Автотовари
	PET_SUPPLIES,        // Зоотовари
	STATIONERY,          // Канцтовари
	CLOTHING_AND_SHOES,  // Одяг та взуття 
	KIDS_GOODS,          // Дитячі товари
	SPORTS,				 // Спорт 
	PHARMACY             // Аптечка
};

// 'Базовий клас' який має спільні поля для товару/продукту(name,price,amount)
class BaseItems {
	string name;
	double price;				
	int amount;
public:
	// Конструктор за замовчуваням
	BaseItems() : name("no name"), price(0.0), amount(0) {}
	// Параметризований 
	BaseItems(string n, double p, int a) : name(n), price(p), amount(a) {}

	void PrintItem()const {
		cout << char(218) << string(20, char(196)) << char(194)
			<< string(20, char(196)) << char(191) << endl;

		cout << char(179) << left << setw(20) << "  Name:" << char(179)
			<< " " << setw(19) << name << char(179) << endl;
		cout << char(195) << string(20, char(196)) << char(197)
			<< string(20, char(196)) << char(180) << endl;

		cout << char(179) << left << setw(20) << "  Price:" << char(179)
			<< " " << setw(19) << price << char(179) << endl;
		cout << char(195) << string(20, char(196)) << char(197)
			<< string(20, char(196)) << char(180) << endl;

		cout << char(179) << left << setw(20) << "  Amount:" << char(179)
			<< " " << setw(19) << amount << char(179) << endl;
		cout << char(195) << string(20, char(196)) << char(197)
			<< string(20, char(196)) << char(180) << endl;



	}
	string Return_Name() const { // через те що name приватний, Market  не може звернитися до нього а цей метод дає її прочитати
		return name;
	}
	double Return_Price()const {
		return price;
	}
	int ReturnCount() const {// повертає кількість товару
		return amount;
	}
	void Increase_Count(int count) {// збільшує кількіть товарів ( AddProduct,AddGoods)
		amount += count;
	}
	void Decrease(int count) { // зменшує кількіст товару (коли продавали)
		amount -= count;
	}


};

class Product : public BaseItems {
	string consumption_term; // термін споживання
	CategoriesProduct categories_product;
public:
	Product() : BaseItems(), consumption_term("no consumption_term"), categories_product(NoneProduct) {}
	Product(string n, string c_t, CategoriesProduct c_p, double p, int a) : BaseItems(n, p, a), consumption_term(c_t), categories_product(c_p) {}

	void PrintProduct() const {
		PrintItem();// загальна інфа (name,price,amount)
		cout << char(179) << left << setw(20) << "  Consumption term:" << char(179)
			<< " " << setw(19) << consumption_term << char(179) << endl;
		cout << char(195) << string(20, char(196)) << char(197)
			<< string(20, char(196)) << char(180) << endl;

		cout << char(179) << left << setw(20) << "  Category:" << char(179)
			<< " " << setw(19) << GetCategory() << char(179) << endl;
		cout << char(192) << string(20, char(196)) << char(193)
			<< string(20, char(196)) << char(217) << endl;
	}


	//Перегляд продуктів
	CategoriesProduct GetCategoryProduct() const {// getter повертає категорію продукту(Перегляд продуктів по категоріях;Збереження бази у файл)
		return categories_product;
	}
	string Return_Term()const {
		return consumption_term;
	}

	string GetCategory() const { // повертає назву категорії у str	(Sell,PrintAll)
		switch (categories_product)	// перевіряє чи підходить значення і виводить уже в текстовуму виді(замість 1 2 3 )
		{
		case NoneProduct:
			return "NoneProduct";
		case Dairy:
			return "Dairy";
		case Bakery:
			return "Bakery";
		case Meat:
			return "Meat";
		case Seafood:
			return "Seafood";
		case Vegetables:
			return "Vegetables";
		case Fruits:
			return "Fruits";
		case Cereals:
			return "Cereals";
		case CannedGoods:
			return "Canned goods";
		case Sauces:
			return "Sauces";
		case FrozenFoods:
			return "Frozen foods";
		case ReadyMeals:
			return "Ready meals";
		case Sweets:
			return "Sweets";
		case Nuts:
			return "Nuts";
		case Snacks:
			return "Snacks";
		case Drinks:
			return "Drinks";
		}
		return "None";	
	}
};

class Goods : public BaseItems {
	CategoriesGoods category_good;
public:
	// Конструктор за замовчуваням
	Goods() : BaseItems(), category_good(NoneGoods) {}
	// Параметризований 
	Goods(string n, CategoriesGoods c_g, double p, int a) : BaseItems(n, p, a), category_good(c_g) {}

	void PrintGoods() const {
		PrintItem();

		cout << char(179) << left << setw(20) << "  Category:" << char(179)
			<< " " << setw(19) << GetCategoryGoods() << char(179) << endl;
		cout << char(192) << string(20, char(196)) << char(193)
			<< string(20, char(196)) << char(217) << endl;
	}

	CategoriesGoods GetCategoriesGoods() const { //Геттер: повертає категорію товару(доступ до праватних полів)
		return category_good;
	}
	string GetCategoryGoods()const {
		switch (category_good) {
		case NoneGoods: return "NoneGoods";
		case HOUSEHOLD_CHEMICALS: return "HOUSEHOLD_CHEMICALS";
		case TEXTILES: return "TEXTILES";
		case COSMETICS: return "COSMETICS";
		case HYGIENE: return "HYGIENE";
		case TABLEWARE:return "TABLEWARE";
		case HOUSEHOLD_GOODS: return "HOUSEHOLD_GOODS";
		case DECOR: return "DECOR";
		case FURNITURE: return "FURNITURE";
		case ELECTRONICS: return "ELECTRONICS";
		case APPLIANCES: return "APPLIANCES";
		case TOOLS: return "TOOLS";
		case AUTO_GOODS: return "AUTO_GOODS";
		case PET_SUPPLIES:return "PET_SUPPLIES";
		case STATIONERY:return "STATIONERY";
		case CLOTHING_AND_SHOES: return "CLOTHING_AND_SHOES";
		case KIDS_GOODS: return "KIDS_GOODS";
		case SPORTS:return "SPORTS";
		case PHARMACY: return "PHARMACY";
		}
		return "None";	 //	спрацює якщо номер категорії не існує

	}

};

class Market {
private:
	vector<Product> product_list;// зберігає кількість продутів(кількість яких не відома тому нам треба зарезервовані комірки)+ push_back + erase
	vector<Goods> goods_list;
public:

	//Перегляд усіх продуктів(товарів)
	void PrintAll() {
		for (const Product p : product_list)
		{
			p.PrintProduct();
			cout << endl;
			
		}
		for (const Goods g : goods_list)
		{
			g.PrintGoods();
			cout << endl;
			
		}
	}

	//Перегляд продуктів(товарів), впорядкованих по категоріях.
	void Print_By_Category() {
		bool found_category = false;
		cout << endl;
		cout << "------------------PRODUCT-----------------" << endl;
		cout << endl;
		for (int i = NoneProduct; i <= Drinks; i++)
		{
			for (const Product p : product_list)
			{
				if (p.GetCategoryProduct() == i) {// перевірка чи збігається катерогія продукту з номером
					p.PrintProduct();
					cout << endl;
					found_category = true;
				}
			}

		}
		cout << endl;
		cout << "------------------GOODS------------------" << endl;
		cout << endl;
		for (int i = NoneGoods; i <= PHARMACY; i++)
		{
			for (const Goods g : goods_list)
			{
				if (g.GetCategoriesGoods() == i) {// перевірка чи збігається катерогія товару з номером
					g.PrintGoods();
					found_category = true;
				}
			}
		}
		if (found_category == false) {
			cout <<"Product/Goods with this category not found!" << endl;
			cout << endl;
		}
		
	}

	//Завантаження бази товарів з файлу.
	void Download() {
		ifstream in("Products_Goods.txt", ios_base::in);
		if (in.is_open()) {
			string type;// для типу запису(Product/Good)
			while (in >> type) { //	зчитує з файлу Product/Good у змінну type 

				string name;//записується назва  Product/Good
				in.ignore(); // видаляє \n  бо тоді він зчитав би порожній рядок 
				getline(in, name);// зчитує весь рядок з файлу (in, name- бере значеня з файлу і ложить у name

				if (type == "Product") {
					string term;
					getline(in, term);

					int category;
					in >> category;

					double price;
					in >> price;

					int amount;
					in >> amount;
					// static_cast<CategoriesProduct>(category) - перетворює номер категорії
					// з файлу на категорію продукту. 
					// static_cast -явне перетворення типів(int-enum)( перетворює 1 на Dairy так би вийшла помилка)
					Product product(name, term, static_cast<CategoriesProduct>(category), price, amount);
					product_list.push_back(product);// додає продукт в кінець списку
				}
				else if (type == "Goods") {
					int category;
					in >> category;
					double price;
					in >> price;
					int amount;
					in >> amount;
					// static_cast<CategoryGoods>(category) - перетворює номер категорії
					// з файлу на категорію товару.
					// static_cast -явне перетворення типів(int-enum)( перетворює 1 на HOUSEHOLD_CHEMICALS так би вийшла помилка)
					Goods goods(name, static_cast<CategoriesGoods>(category), price, amount);
					goods_list.push_back(goods);
				}


			}
			in.close();					 
		}
		else {
			cout << "File can't opened. Error!";
		}

	}

	// Пошук певного товару(продукту) з видачею інформації про товар(продукт).
	void Search(string name) {
		bool found = false;
		for (const Product p : product_list)
		{
			if (name == p.Return_Name()) {
				p.PrintProduct();
				found = true;
			}
		}
		for (const Goods g : goods_list)
		{
			if (name == g.Return_Name())
			{
				g.PrintGoods();
				cout << endl;
				found = true;
			}
		}
		if (found == false) {
			cout << "Product/Goods - " << name << " not found" << endl;
		}


	}

	// Додавання продукту(товару) у базу(урахувати, що товар у базі може бути наявний або ні).
	void AddProduct(Product newproduct) {
		for (Product& p : product_list)	//
		{
			if (p.Return_Name() == newproduct.Return_Name() && p.Return_Term() == newproduct.Return_Term()) {
				p.Increase_Count(newproduct.ReturnCount());// додає до вже існуючого
				cout << newproduct.Return_Name() << ", added to existing product, " << "count: " << newproduct.ReturnCount() << endl;
				p.PrintProduct();
				return;
			}
		}
		product_list.push_back(newproduct);	// додаванян нового в кінець 
		cout << endl;
		cout << "Add new product: " << endl;
		newproduct.PrintProduct();
		
	
	}
	void AddGoods(Goods newgood) {
		for (Goods& g : goods_list)
		{
			if (g.Return_Name() == newgood.Return_Name()) {
				g.Increase_Count(newgood.ReturnCount());
				cout << newgood.Return_Name() << ", added to existing good, " << "count: " << newgood.ReturnCount() << endl;
				g.PrintGoods();
				return;
			}
		}
		goods_list.push_back(newgood);
		cout << endl;
		cout << "Add new good:" << newgood.Return_Name() << endl;
		newgood.PrintGoods();
		


	}

	//Видалення певного товару(продукту) з бази.
	void Delete(string name) {
		for (int i = 0; i < product_list.size(); i++)
		{
			if (name == product_list[i].Return_Name()) { 
				product_list.erase(product_list.begin() + i);// begin() + i - вказує на той обєкт який видаляємо
				cout << name << " is deleted" << endl;
				return;
			}

		}
		for (int i = 0; i < goods_list.size(); i++)
		{
			if (name == goods_list[i].Return_Name()) {
				goods_list.erase(goods_list.begin() + i);// begin() + i - вказує на той обєкт який видаляємо 
				cout << name << "is deleted" << endl;
				return;	  
			}

		}
		cout << name << " no found" << endl;
	}

	//Продаж товару(з видачею чеку).
	void Sell(string name, int count) {
		for (Product& p : product_list)
		{
			if (name == p.Return_Name()) {
				if (count <= 0) {
					throw exception("Count must be greater than 0");
				}
				if (count > p.ReturnCount()) {
					throw exception("This quantity of products isn't available");
				}
				double total_price = p.Return_Price() * count;
				p.Decrease(count); // віднімає кількість проданого від загальної кількості

				cout << endl;
				cout << "------------------------------" << endl;
				cout << right << setw(18) << "CHECK" << endl;
				cout << "         AbbSuperMarket" << endl;
				cout << "  e-mail: abb@supermarket.com" << endl;
				cout << "    HOTLINE 123-456-789" << endl;
				cout << endl;
				cout << "       CHECK No 951357" << endl;
				cout << "     Cashier: Nastia K.A." << endl;
				cout << endl;
				cout << left << setw(18) << "Dep." << "1" << endl;
				cout << left << setw(18) << "Paydesk" << "4" << endl;
				cout << "------------------------------" << endl;
				cout << left << setw(18) << "Product:" << name << endl;
				cout << left << setw(18) << "Category:" << p.GetCategory() << endl;
				cout << left << setw(18) << "Term: " << p.Return_Term() << endl;
				cout << left << setw(18) << "Quantity:" << count << endl;
				cout << left << setw(18) << "Price:" << p.Return_Price() << endl;
				cout << "------------------------------" << endl;
				cout << left << setw(18) << "TOTAL:" << total_price << " UAH" << endl;
				cout << "------------------------------" << endl;
				cout << "   Thank you for shopping!" << endl;
				cout << endl;
				return;
			}

		}

		for (Goods& g : goods_list)
		{
			if (name == g.Return_Name()) {
				if (count <= 0) {
					throw exception("Count must be greater than 0");
				}
				if (count > g.ReturnCount()) {
					throw exception("This quantity of goods isn't available");
				}
				double total_price = g.Return_Price() * count;
				g.Decrease(count);// віднімає кількість проданого від загальної кількості
				cout << endl;
				cout << "------------------------------" << endl;
				cout << right << setw(18) << "CHECK" << endl;
				cout << "         AbbSuperMarket" << endl;
				cout << "  e-mail: abb@supermarket.com" << endl;
				cout << "    HOTLINE 123-456-789" << endl;
				cout << endl;
				cout << "       CHECK No 951357" << endl;
				cout << "     Cashier: Nastia K.A." << endl;
				cout << endl;
				cout << left << setw(18) << "Dep." << "1" << endl;
				cout << left << setw(18) << "Paydesk" << "4" << endl;
				cout << "------------------------------" << endl;
				cout << left << setw(18) << "Product:" << name << endl;
				cout << left << setw(18) << "Category:" << g.GetCategoryGoods() << endl;

				cout << left << setw(18) << "Quantity:" << count << endl;
				cout << left << setw(18) << "Price:" << g.Return_Price() << endl;
				cout << "------------------------------" << endl;
				cout << left << setw(18) << "TOTAL:" << total_price << " UAH" << endl;
				cout << "------------------------------" << endl;
				cout << "   Thank you for shopping!" << endl;
				cout << endl;
				return;
			}

		}
		cout << "Error, product/good not found" << endl;

	}

	// Збереження бази товарів(у файл).
	void Save() {
		ofstream out("Products_Goods.txt", ios_base::out);
		if (out.is_open()) {
			for (const Product& p : product_list)
			{
				out << "Product" << endl;
				out << p.Return_Name() << endl;
				out << p.Return_Term() << endl;
				out << p.GetCategoryProduct() << endl;
				out << p.Return_Price() << endl;
				out << p.ReturnCount() << endl;
			}
			for (const Goods& g : goods_list)
			{
				out << "Goods" << endl;
				out << g.Return_Name() << endl;
				out << g.GetCategoriesGoods() << endl;
				out << g.Return_Price() << endl;
				out << g.ReturnCount() << endl;
			}
			out.close();
			cout << "Saved" << endl;
		}

		else {
			cout << "File can't opened. Error!";
			return;
		}
	}

};



int main()
{
	Market market;// створюємо обєкт Market ( пока що він прожній)
	market.Download();// завантазуємо в нього продукти і товари
 
	int choice;

	do
	{
		cout<< "\tMENU" << endl;
		cout << "   1. Add Product" << endl;
		cout << "   2. Add Goods" << endl;
		cout << "   3. Save" << endl;
		cout << "   4. Print By Category" << endl;
		cout << "   5. Search" << endl;
		cout << "   6. Delete" << endl;
		cout << "   7. Sell" << endl;
		cout << "   8. Print all" << endl;
		cout << "   0. Exit" << endl;
		cout << "Enter choice: " << endl;
		cin >> choice;


		switch (choice)
		{
		case 1: {
			Product milk("Milk", "30.11.2026", Dairy, 42.5, 20); // add
			market.AddProduct(milk);

			Product chesse("Cheese", "12.12.12", Dairy, 120.12, 5);// new
			market.AddProduct(chesse);
			break;
		}
		case 2: {
			Goods soap("Soap", HYGIENE, 100.20, 6);	//new
			market.AddGoods(soap);

			Goods shampoo("Shampoo", COSMETICS, 120, 12); //add
			market.AddGoods(shampoo);
			break;
		}
		case 3: {
			market.Save();
			break;
		}
		case 4: {
			market.Print_By_Category();
			break;
		}
		case 5: {
			cout << endl;
			cout << "Seach..." << endl;
			market.Search("Washing powder"); //є
			market.Search("powder"); //немає
			break;

		}
		case 6: {
			market.Delete("Milk");
			market.Delete("Potato");
			break;

		}
		case 7: {

			try
			{
				market.Sell("Apples", 3);
				market.Sell("Towel", 2);
				market.Sell("Towel", 2555);
			}
			catch (exception& ex)
			{
				cout << endl;
				cout << ex.what();
			}
			break;

		}
		case 8: {
			market.PrintAll();
			break;

		}
		case 0: {
			cout << "Goodbye!!!" << endl;
			break;
		}

		default:
			cout << "Error incorrect choice";
			break;
		}

	} while (choice != 0);
	

   
	

	

	



	


	

   

}




/*
### 1\.Супермаркет

Створити ієрархію класів для подання товарів Супермаркетою :

*Продукт(назва, термін споживання, категорія — молочні, хлібобулочні та ін., ціна, кількість).

*Товар(назва, категорія — побутова хімія, текстиль та ін., ціна, кількість).

Створити програму для роботи Супермаркету :

*Додавання продукту(товару) у базу(урахувати, що товар у базі може бути наявний або ні).

* Збереження бази товарів(у файл).

* Завантаження бази товарів з файлу.

* Перегляд продуктів(товарів), впорядкованих по категоріях.

* Пошук певного товару(продукту) з видачею інформації про товар(продукт).

* Видалення певного товару(продукту) з бази.

* Продаж товару(з видачею чеку).
*/