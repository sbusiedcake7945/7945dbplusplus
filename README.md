# 7945DB++ - Güvenli ve Okunamaz C++ Database Sistemi

7945DB++, `.7945db` uzantılı tamamen okunamaz database dosyaları ve `.7945d` uzantılı özel fonksiyon tanımlama dosyaları ile çalışan güvenli bir **C++17** database kütüphanesidir.

## 🚀 Özellikler

- 🔒 **Tamamen Okunamaz**: `.7945db` dosyaları AES-256-CBC ile şifrelenmiş binary formatta
- 📝 **Özel Fonksiyon Desteği**: `.7945d` dosyaları ile özel database fonksiyonları tanımlanır
- 🛡️ **Sıfır Bellek Sızıntısı**: OpenSSL EVP context'leri `unique_ptr` RAII ile yönetilir
- 🔧 **Esnek API**: Node.js sürümüyle birebir aynı mantıkta çalışan metodlar
- 📊 **Zengin Fonksiyonlar**: Arama, istatistik, analiz ve daha fazlası
- ⚡ **Kod Üretici**: `Interpreter7945`, `database.7945d`'yi okuyarak `database.hpp` ve `database.cpp` üretir

## 📦 Bağımlılıklar

- C++17 uyumlu bir derleyici (GCC 15+ veya Clang 15+)
- CMake 3.10+
- OpenSSL (3.x)
- [nlohmann/json](https://github.com/nlohmann/json) (include/nlohmann/json.hpp olarak dahil)

## 📥 Kurulum ve Kullanım

### 1. Kütüphaneyi İndirme

#### Git ile Klonlama:
```bash
git clone https://github.com/sbusiedcake7945/7945dbplusplus.git
cd 7945dbplusplus
```

#### 📖 Öğretici: Git Clone Sonrası İlk Çalıştırma

Klonlama işleminden sonra projeyi hemen test etmek için şu adımları izleyin:

1. **Build Klasörü Oluşturun ve CMake'i Hazırlayın:**
   ```bash
   cmake -B build -S .
   ```

2. **Derleme İşlemini Başlatın:**
   ```bash
   cmake --build build
   ```
   *Bu aşamada `7945db_compiler` önce derlenir ve ardından `database.7945d` dosyanızdan `database.hpp` ve `database.cpp` dosyalarını otomatik olarak üretir.*

3. **Örnek Uygulamayı Çalıştırın:**
   ```bash
   ./build/main
   ```
   *Bu komut, `src/main.cpp` içindeki örnek kodları çalıştırarak şifreli bir database dosyası oluşturur ve içeriğini ekrana yazdırır.*

---

### 📦 Projenize Dahil Etme (CMake)

7945DB++'ı kendi C++ projenizde kullanmak için `FetchContent` yöntemini kullanmanız önerilir.

`CMakeLists.txt` dosyanıza şu satırları ekleyin:

```cmake
include(FetchContent)

FetchContent_Declare(
  7945db
  GIT_REPOSITORY https://github.com/sbusiedcake7945/7945dbplusplus.git
  GIT_TAG main # veya belirli bir sürüm/commit
)

FetchContent_MakeAvailable(7945db)

# Kendi hedefinize bağlayın
target_link_libraries(kendi_projeniz PRIVATE 7945db)
```

## 🏗️ Derleme (Yerel Test)

```bash
cmake -B build -S .
cmake --build build
```

İlk `cmake --build build` komutu:
1. `7945db_compiler` çalıştırılabilir dosyasını derler
2. `database.7945d`'yi okuyarak `include/database.hpp` ve `src/database.cpp` **otomatik üretir**
3. Üretilen dosyaları kullanarak ana `main` çalıştırılabilir dosyasını derler

> `database.cpp` ve `database.hpp` başlangıçta boştur — her derlemede `database.7945d`'den
> yeniden üretilir. Bu dosyaları elle düzenlemeyin.

## 🎯 Hızlı Başlangıç

```cpp
#include "database.hpp"

int main() {
    Database7945 db;

    // Database dosyasını ayarla
    db.file("./veritabanim.7945db");

    // Tablo ve değişken ekle
    db.add({{"type", "table"}, {"name", "kullanicilar"}});
    db.add({{"type", "variable"}, {"name", "kullanici-adi"},
            {"table", "kullanicilar"}, {"value", "str"}, {"cstm_value", "admin"}});
    db.add({{"type", "variable"}, {"name", "sifre"},
            {"table", "kullanicilar"}, {"value", "str"}, {"cstm_value", "123456"}});

    // Değer oku
    json kullanici = db.get({{"table", "kullanicilar"}, {"name", "kullanici-adi"}});
    std::cout << "Kullanici: " << kullanici.dump() << std::endl; // "admin"

    // Değer güncelle
    db.set("kullanicilar", "sifre", "yeniSifre123");

    // Database'i göster
    db.show();

    return 0;
}
```

### Gelişmiş Fonksiyonlar (.7945d'den üretilenler)

```cpp
// Tüm tabloları listele
json tablolar = db.listTables();

// Tablo detaylarını getir
json info = db.getTableDetails({{"tableName", "kullanicilar"}});

// Değer ara
json sonuclar = db.searchValues({{"searchTerm", "admin"}});

// İstatistikler
json stats = db.getStatistics();
std::cout << "Tablo: " << stats["tableCount"] << ", Değişken: " << stats["totalVariables"] << std::endl;

// Değişkenleri listele
json degiskenler = db.listVariables({{"tableName", "kullanicilar"}});
```

## 📁 Dosya Yapısı

```
7945.db++/
├── database.7945d          ← Özel fonksiyon tanımları (DEĞİŞTİRMEYİN)
├── CMakeLists.txt
├── include/
│   ├── Interpreter7945.hpp ← Yorumlayıcı sınıf başlığı
│   ├── database.hpp        ← OTOMATİK ÜRETİLİR (cmake --build build)
│   └── nlohmann/json.hpp
├── src/
│   ├── Interpreter7945.cpp ← Yorumlayıcı & kod üretici
│   ├── compiler_main.cpp   ← Derleyici giriş noktası
│   ├── database.cpp        ← OTOMATİK ÜRETİLİR (cmake --build build)
│   └── main.cpp            ← Örnek kullanım
├── LICENSE.txt
├── README.md
└── README.txt
```

### .7945db Dosyaları
- 🔒 AES-256-CBC şifreli, binary formatta — tamamen okunamaz
- 📁 Kullanıcı tarafından belirlenen herhangi bir yerde olabilir
- 💾 Her `set()` / `add()` çağrısında otomatik kaydeder

### .7945d Dosyaları
- 📝 Özel database fonksiyonlarını tanımlar (DSL sözdizimi)
- 🔧 `Interpreter7945` tarafından ayrıştırılır ve C++ metodlarına dönüştürülür
- 🎯 `database.hpp` ve `database.cpp` bu dosyadan üretilir

## 🛠️ API Referansı

### Temel Metodlar

#### `db.file(path)` → `Database7945&`
Database dosyasını ayarlar. Yoksa oluşturur, varsa yükler.
```cpp
db.file("./veritabanim.7945db");
```

#### `db.add(options)` → `Database7945&`
Tablo veya değişken ekler.
```cpp
// Tablo ekle
db.add({{"type", "table"}, {"name", "urunler"}});

// Değişken ekle
db.add({{"type", "variable"}, {"name", "fiyat"},
        {"table", "urunler"}, {"value", "num"}, {"cstm_value", 100}});
```

#### `db.get(options)` → `json`
Değişken değerini okur.
```cpp
json deger = db.get({{"table", "urunler"}, {"name", "fiyat"}});
```

#### `db.set(table, variable, value)` → `Database7945&`
Değişken değerini günceller.
```cpp
db.set("urunler", "fiyat", 150);
```

#### `db.show()` → `Database7945&`
Database içeriğini konsola yazdırır.

### .7945d'den Üretilen Fonksiyonlar

| Metod | Açıklama |
|---|---|
| `listTables()` | Tüm tablo adlarını döner |
| `getTableDetails({tableName})` | Tablo detaylarını döner |
| `readVariable({tableName, varName})` | Değişken değerini okur |
| `listVariables({tableName})` | Tablodaki değişkenleri listeler |
| `searchValues({searchTerm})` | Tüm değerlerde arama yapar |
| `getStatistics()` | Tablo/değişken istatistikleri |
| `readWithConditions({tableName, conditions})` | Koşullu okuma |
| `analyzeSchema()` | Şema analizi |
| `validateData()` | Veri doğrulama raporu |
| `exportData({export.format})` | Veri dışa aktarma |

## 🔒 Güvenlik

7945DB++, verilerinizi çok katmanlı şifreleme ile korur:

- 🔑 **AES-256-CBC** şifreleme (OpenSSL EVP API)
- 🎲 **Rastgele IV**: Her kayıtta yeni 16-byte IV üretilir
- 🛡️ **RAII Bellek Yönetimi**: `unique_ptr` ile EVP context sızdırması sıfır
- 📁 Dosya bütünlük kontrolleri

## 💡 Örnek Senaryolar

### Kullanıcı Yönetimi
```cpp
Database7945 db;
db.file("./kullanicilar.7945db");

db.add({{"type", "table"}, {"name", "kullanicilar"}});
db.add({{"type", "variable"}, {"name", "email"}, {"table", "kullanicilar"}, {"value", "str"}});
db.add({{"type", "variable"}, {"name", "sifre"}, {"table", "kullanicilar"}, {"value", "str"}});
db.add({{"type", "variable"}, {"name", "rol"},   {"table", "kullanicilar"}, {"value", "str"}, {"cstm_value", "kullanici"}});

db.set("kullanicilar", "email", "ali@example.com");
db.set("kullanicilar", "sifre", "guvenliSifre123");

// Ara
json sonuclar = db.searchValues({{"searchTerm", "ali"}});
```

### Ürün Kataloğu
```cpp
Database7945 db;
db.file("./urunler.7945db");

db.add({{"type", "table"}, {"name", "urunler"}});
db.add({{"type", "variable"}, {"name", "isim"},  {"table", "urunler"}, {"value", "str"}});
db.add({{"type", "variable"}, {"name", "fiyat"}, {"table", "urunler"}, {"value", "num"}});
db.add({{"type", "variable"}, {"name", "stok"},  {"table", "urunler"}, {"value", "num"}});

json stats = db.getStatistics();
std::cout << "Toplam " << stats["tableCount"] << " tablo, "
          << stats["totalVariables"] << " degisken" << std::endl;
```

## 🐛 Sorun Giderme

### Database dosyası okunamıyor
```cpp
try {
    db.file("./veritabanim.7945db");
} catch (const std::exception& e) {
    std::cerr << "Database hatasi: " << e.what() << std::endl;
}
```

### Değişken bulunamadı hatası
```cpp
try {
    json val = db.get({{"table", "tablo"}, {"name", "degisken"}});
} catch (const std::exception& e) {
    std::cerr << e.what() << std::endl;
}
```

### Yeniden derleme (database.7945d değiştiğinde)
```bash
cmake --build build
```

## 📄 Lisans

MIT License - detaylar için LICENSE.txt dosyasına bakın.

## Sorunlar

[![github sorun](https://img.shields.io/badge/sorununuz-varsa_t%C4%B1klay%C4%B1n-blue?logo=github)](https://github.com/sbusiedcake7945/7945dbplusplus/issues)

---

**7945DB++** - Güvenli, sıfır sızıntı, tamamen C++ database çözümünüz! 🚀