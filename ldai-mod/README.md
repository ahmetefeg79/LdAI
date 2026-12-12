# ldAI (Geode mod)

## Ne yapıyor
- Ana menüye sağ alt köşede ldAI ikonu ekler, tıklayınca bir popup açılır.
- Her oynadığın levelde (`PlayLayer`) placed objeleri okuyup
  `ldai-memory/<levelID>.json` olarak kaydeder, ayrıca `memory_summary.json`
  içinde obje id'lerinin genel frekansını tutar (en sık kullanılan objeleri
  görmek için). Kayıt yeri: modun kendi save klasörü
  (`Mod::get()->getSaveDir()/ldai-memory`).
- Popup şu an sadece "kaç level kaydedildi"ni gösteriyor ve "level üret"
  butonu bir uyarı veriyor — asıl üretim mantığı (Python tarafında yazdığımız
  `gd-level-generator`) henüz buraya bağlanmadı.

## Dürüst uyarılar
- `GameObject`, `GJGameLevel` alan adları (`m_objectID`, `m_levelName`,
  `m_levelID` gibi) Geode SDK'nın hafızamdaki haliyle yazıldı; SDK sürümün
  farklıysa derleme hatası alabilirsin. Hata mesajındaki alan adını bana
  yapıştır, düzeltirim.
- Renk kanalı (`colorChannel`) şu an 0 yazılıyor, gerçek değeri okumak için
  `GameObject.hpp`'deki güncel alana bakmak lazım.
- "Level üret" butonu henüz generatöre bağlı değil — Python tarafındaki
  mantığı C++'a taşımak ayrı bir iş, istersen onu da yaparız.

## Derleme (bilgisayarına bir şey kurmadan)
1. Bu klasörü GitHub'a bir repo olarak yükle.
2. `mod.json` içindeki `repository` alanını kendi repo linkinle değiştir.
3. Push ettiğinde `.github/workflows/build.yml` otomatik derler
   (Windows + Android). Actions sekmesinden `.geode` dosyasını indirip
   Geode launcher'a sürükle-bırak yaparsın.

## Yerel derleme (istersen)
Geode CLI ve SDK kuruluysa:
```
geode build
```
