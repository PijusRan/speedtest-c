# Generate ~1MB of random data to upload
head -c 1000000 /dev/urandom > /tmp/payload.bin

curl -A "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36" \
     -X POST \
     -F "content=@/tmp/payload.bin" \
     -w "\nHTTP: %{http_code}  Upload size: %{size_upload}  Time: %{time_total}\n" \
     "http://speedtest.a-mobile.biz:8080/speedtest/upload.php"
