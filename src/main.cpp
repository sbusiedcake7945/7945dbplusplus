#include "database.hpp"
#include <iostream>

int main() {
    try {
        Database7945 db;
        
        // Database dosyasını ayarla
        db.file("./veritabanim.7945db");
        
        // Tablo ve değişken ekle
        json addKullanicilarOptions = {
            {"type", "table"},
            {"name", "kullanicilar"}
        };
        db.add(addKullanicilarOptions);
        
        json addKullaniciAdiOptions = {
            {"type", "variable"},
            {"name", "kullanici-adi"},
            {"table", "kullanicilar"},
            {"value", "str"},
            {"cstm_value", "admin"}
        };
        db.add(addKullaniciAdiOptions);
        
        json addSifreOptions = {
            {"type", "variable"},
            {"name", "sifre"},
            {"table", "kullanicilar"},
            {"value", "str"},
            {"cstm_value", "123456"}
        };
        db.add(addSifreOptions);
        
        // Değer oku
        json getOptions = {
            {"table", "kullanicilar"},
            {"name", "kullanici-adi"}
        };
        json kullanici = db.get(getOptions);
        std::cout << "Kullanici: " << kullanici.dump() << std::endl;
        
        // Değer güncelle
        db.set("kullanicilar", "sifre", "yeniSifre123");
        
        // Gelişmiş fonksiyonu kullan: readVariable
        json readVarOptions = {
            {"tableName", "kullanicilar"},
            {"varName", "sifre"}
        };
        json sifre = db.readVariable(readVarOptions);
        std::cout << "Okunan Sifre: " << sifre.dump() << std::endl;
        
        // Database'i göster
        db.show();

    } catch (const std::exception& e) {
        std::cerr << "Main execution error: " << e.what() << std::endl;
    }

    return 0;
}
