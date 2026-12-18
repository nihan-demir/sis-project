#include <pqxx/pqxx>
#include <iostream>
#include <stdexcept>

int main() {
    try {
        pqxx::connection conn("");

        {
            pqxx::work tx(conn);
            tx.exec(
                "CREATE TEMP TABLE rollback_check "
                "(id INTEGER PRIMARY KEY)"
            );
            tx.exec("INSERT INTO rollback_check VALUES (1)");
            tx.commit();
        }

        bool rejected = false;

        try {
            pqxx::work tx(conn);
            tx.exec("INSERT INTO rollback_check VALUES (2)");
            tx.exec("INSERT INTO rollback_check VALUES (1)");
            tx.commit();
        } catch (const pqxx::unique_violation&) {
            rejected = true;
        }

        pqxx::read_transaction check(conn);

        auto result = check.exec(
            "SELECT id FROM rollback_check ORDER BY id"
        );

        if (!rejected || result.size() != 1 ||
            result[0][0].as<int>() != 1) {
            throw std::runtime_error("Rollback verification failed.");
        }

        check.commit();

        std::cout << "[PASS] Transaction rollback verified.\n";
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "[FAIL] " << e.what() << '\n';
        return 1;
    }
}
