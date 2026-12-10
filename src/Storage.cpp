#include "Bank.h"
#include <fstream>
#include <iomanip>
#include <limits>
namespace fs = std::filesystem;
Bank::Bank(fs::path path) : file(std::move(path)) {
    if (fs::exists(file)) {
        load();
    }
}
void Bank::save() const {
    if (file.has_parent_path()) {
        fs::create_directories(file.parent_path());
    }
    auto temp = file;
    temp += ".tmp";
    std::ofstream out;
    out.exceptions(std::ios::failbit | std::ios::badbit);
    out.open(temp);
    out << "BANK1 " << next << " " << people.size() << " " << events.size() << "\n";
    for (auto &[id, p] : people) {
        auto c = dynamic_cast<Client *>(p.get());
        out << p->role() << " " << id << " " << std::quoted(p->name()) << " " << p->salt_ << " "
            << p->hash_ << " " << (c ? c->balance() : dynamic_cast<Employee &>(*p).salary())
            << "\n";
    }
    for (auto e : events) {
        out << e.time << " " << e.from << " " << e.to << " " << e.amount << "\n";
    }
    out.close();
    fs::rename(temp, file);
}
void Bank::load() {
    std::ifstream in(file);
    std::string version;
    size_t count, entries;
    require((in >> version >> next >> count >> entries) && version == "BANK1" && count > 0 &&
                next > 1,
            "Invalid data header");
    for (size_t i = 0; i < count; ++i) {
        std::string role, name, salt, hash;
        int id;
        Money value;
        require((in >> role >> id >> std::quoted(name) >> salt >> hash >> value) && id < next &&
                    !people.count(id) && salt.size() == 32 && hash.size() == 64,
                "Invalid account record");
        std::unique_ptr<Person> p;
        if (role == "Client") {
            p = std::make_unique<Client>(id, name, value);
        } else if (role == "Employee") {
            p = std::make_unique<Employee>(id, name, value);
        } else {
            require(role == "Admin" && id == 1, "Invalid role");
            p = std::make_unique<Admin>(id, name, value);
        }
        p->salt_ = salt;
        p->hash_ = hash;
        people.emplace(id, std::move(p));
    }
    require(lookup(1).role() == "Admin", "Missing administrator");
    for (size_t i = 0; i < entries; ++i) {
        Event e{};
        require((in >> e.time >> e.from >> e.to >> e.amount) && e.amount > 0 && e.from >= 0 &&
                    e.to >= 0 && e.from != e.to && e.from < next && e.to < next,
                "Invalid transaction");
        events.push_back(e);
    }
    in >> std::ws;
    require(in.eof() && !in.bad(), "Unexpected data");
}
