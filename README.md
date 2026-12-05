# Docker Tabanlı Sunucular — Proje ve Test Raporu

## 1. Araştırma / Proje Başlığı ve Kapsam

* **Başlık:** Docker tabanlı sunucular
* **Amaç:** Basit bir C++ HTTP web sunucusunu izole bir Linux Docker konteyneri içinde derlemek, yerel ortamda çalıştırmak, ağ üzerinden test etmek ve elde edilen bulguları değerlendirmek.

## 2. Yöntem, Uygulama Adımları ve Konteyner Yapılandırması

### Kullanılan Araçlar

* **Konteyner Platformu:** Docker Desktop (Linux konteyner motoru)
* **Programlama Dili ve Derleyici:** C++ (`g++` ile Ubuntu 22.04 konteyner ortamında derleme)
* **Test Araçları:** Windows PowerShell (`Invoke-WebRequest`), `docker` CLI komutları ve Microsoft Edge tarayıcısı

### Uygulama Adımları

1. `docker-web-sunucusu` klasörü altında `server.cpp` ve `Dockerfile` yapılandırma dosyaları oluşturuldu.
2. `server.cpp` içerisinde POSIX soket çağrıları (`socket`, `setsockopt`, `bind`, `listen`, `accept`, `read`, `send`) kullanılarak `0.0.0.0:8080` adresinde dinleme yapan ve HTTP `200 OK` yanıtıyla HTML sayfa sunan sunucu kodu yazıldı.
3. `Dockerfile` ile `ubuntu:22.04` temel imajı seçildi, `g++` derleyicisi kuruldu, çalışma dizini `/app` olarak ayarlandı, `server.cpp` kopyalanıp `g++ -O2 server.cpp -o server` ile derlendi, `8080` portu açıldı ve `./server` komutu başlangıç komutu olarak tanımlandı.
4. `docker build -t basit-web-sunucusu .` komutu ile imaj oluşturuldu.
5. `docker run -d -p 8080:8080 --name web-test-konteyner basit-web-sunucusu` komutu ile konteyner arka planda başlatıldı ve ana makinenin `8080` portu konteynerin `8080` portuna yönlendirildi.

### Konteyner Yapılandırması (`Dockerfile`)

```dockerfile
FROM ubuntu:22.04

RUN apt-get update && apt-get install -y g++ && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY server.cpp .

RUN g++ -O2 server.cpp -o server

EXPOSE 8080

CMD ["./server"]
```

## 3. Test Raporu ve Bulgular

### Gerçekleştirilen Testler

* **İmaj Oluşturma (`docker build -t basit-web-sunucusu .`):** 11 aşamalı derleme başarıyla tamamlandı ve `basit-web-sunucusu:latest` imajı oluşturuldu.
* **Konteyner Çalıştırma (`docker run` ve `docker ps -a`):** `web-test-konteyner` (`241372da4f9c`) konteyneri `Up` durumda ve `0.0.0.0:8080->8080/tcp` port eşlemesiyle çalıştırıldı.
* **Konteyner Logları (`docker logs web-test-konteyner`):** `Sunucu http://0.0.0.0:8080 adresinde baslatildi...` çıktısı ile `Yeni istek alindi (160 byte)` ve `Yeni istek alindi (707 byte)` kayıtları doğrulandı.
* **HTTP İstek Testi (`Invoke-WebRequest -Uri http://localhost:8080`):** `StatusCode : 200`, `StatusDescription : OK`, `RawContentLength : 250` ve beklenen HTML gövdesi alındı.
* **Tarayıcı Doğrulaması (`localhost:8080` — Microsoft Edge):** "Merhaba! Docker Konteyneri Basariyla Calisiyor." başlığı ve açıklama metni görüntülendi (Opera'da açılmayan sayfa Edge üzerinden doğrulandı; PowerShell'de `curl` yerine `Invoke-WebRequest` kullanıldı).

<img width="1917" height="1012" alt="Ekran görüntüsü 2026-12-05 170713" src="https://github.com/user-attachments/assets/ce548edd-19d5-4c81-82e4-5f2fe1014540" />


## 4. Sonuç ve Değerlendirme

### Bulguların Beklenen Davranışla Karşılaştırılması

* **Beklenen Davranış:** Yerel Windows makinede Linux soket başlıkları veya derleyici bağımlılıklarıyla uğraşmadan, izole bir Linux konteyneri içinde derlenen C++ sunucusunun `8080` portundan gelen HTTP isteklerine `200 OK` yanıtı ve HTML sayfası dönmesi.
* **Karşılaştırma:** İmaj oluşturma, konteyner başlatma, PowerShell isteği, log çıktıları ve Microsoft Edge görünümü beklenen davranışla birebir örtüştü.

### Sistemin Sınırlılıkları

* **Tek İş Parçacıklı İstek İşleme:** Sunucu `while (true)` döngüsünde bağlantıları sırayla kabul ettiği için yüksek eşzamanlı trafikte yanıt süresi artabilir.
* **Kalıcı Depolama (Volume) Eksikliği:** Loglar standart çıktıya yazılmakta olup harici bir Docker volume veya dosya kaydı yapılandırılmamıştır.
* **Şifresiz HTTP ve Statik Yanıt:** Sunucu yalnızca HTTP/1.1 üzerinden sabit bir HTML yanıtı sunmakta; HTTPS/TLS veya dinamik yönlendirme içermemektedir.

### Çıkarımlar

1. **Ortam Bağımsızlığı ve İzolasyon:** Windows'ta yerel olarak bulunmayan Linux soket kütüphaneleri (`<netinet/in.h>`, `<sys/socket.h>`) ve `g++` derleyicisi, `Dockerfile` ile `ubuntu:22.04` içinde izole biçimde çalıştırıldı.
2. **Port Yönlendirme ve Test Edilebilirlik:** `-p 8080:8080` eşlemesi sayesinde konteyner içindeki sunucuya ana makineden `Invoke-WebRequest` ve tarayıcı üzerinden erişilip loglarla doğrulandı.
