#include "models.hpp"
#include <iostream>
#include <cassert>
#include <system_error>

int main() {
    using namespace sqlite_orm;

    auto db = makeStorage();
    db.sync_schema();

    // Create
    int books = db.insert(Category{0, "Books"});
    int electronics = db.insert(Category{0, "Electronics"});

    int book = db.insert(Product{0, "Effective C++", 12.99, books});
    int mouse = db.insert(Product{0, "WLMouse Beast X Max", 125, electronics});
    int keyboard = db.insert(Product{0, "Rainy 75 Pro", 99.99, electronics});

    
    // Read
    auto products = db.get_all<Product>(where(c(&Product::category_id) == electronics));
    assert(products.size() == 2);
    std::cout << "Electronics:\n";
    for (const auto& product : products) {
        std::cout << product.name << ": " << product.price << "\n";
    }

    // Update
    auto product = db.get<Product>(keyboard);
    product.category_id = books;
    db.update(product);
    assert(db.get<Product>(keyboard).category_id == books);
    assert(db.count<Product>(where(c(&Product::category_id) == electronics)) == 1);
    std::cout << "Keyboard moved to Books category.\n";

    // Delete
    db.remove<Category>(electronics);
    assert(!db.get_pointer<Category>(electronics));
    assert(!db.get_pointer<Product>(mouse));
    assert(db.get_pointer<Product>(keyboard));
    assert(db.get_pointer<Product>(book));
    assert(db.count<Product>() == 2);
    assert(db.count<Category>() == 1);

    std::cout << "Remaining Products (after removing electronics category):\n";
    for (const auto& item : db.get_all<Product>())
        std::cout << item.name << ": " << item.price << "\n";


    bool rejected = false;
    try {
        db.insert(Product{0, "Invalid product", 10, electronics});
    } catch (const std::system_error& e) {
        if ((e.code().value() & 0xff) != SQLITE_CONSTRAINT) throw;
        rejected = true;
    }
    assert(rejected);
    assert(db.count<Product>() == 2);
    std::cout << "All CRUD checks passed\n";
}