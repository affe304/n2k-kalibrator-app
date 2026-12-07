# Kalibrator – Android-app

Visar N2K-kalibratorns sida från ESP:n och lägger till:
- WiFi mot kalibratorn och mobildata för sjökort, prognos och AI samtidigt
- sjökortsbitar sparas när de visas och fungerar utan täckning
- skärmen hålls tänd
- grunt- och vindlarm även när appen ligger i bakgrunden
- hittar kalibratorn själv (192.168.4.1, sparad adress eller mDNS)

Bygg: varje push till `main` bygger en APK i GitHub Actions och lägger den under Releases.
Signeringsnyckeln ligger i `keystore/` så att nya versioner kan installeras ovanpå de gamla. Håll repot privat.
