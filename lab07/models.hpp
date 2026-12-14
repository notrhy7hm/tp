#pragma once
#include <string>
#include <sqlite_orm.h>

struct Category {
    int id;
    std::string name;
};

struct Product {
    int id;
    std::string name;
    double price;
    int category_id;
};

inline auto makeStorage() {
    using namespace sqlite_orm;

       return make_storage(":memory:",
        make_table("categories",
            make_column("id", &Category::id, primary_key().autoincrement()),
            make_column("name", &Category::name)),
        make_table("products",
            make_column("id", &Product::id, primary_key().autoincrement()),
            make_column("name", &Product::name),
            make_column("price", &Product::price),
            make_column("category_id", &Product::category_id),
            foreign_key(&Product::category_id)
                .references(&Category::id).on_delete.cascade()));
}