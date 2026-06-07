

https://github.com/user-attachments/assets/d62e207f-4bfb-4e7f-818c-d843b2b65e5a

During testing on Android SDK 36, the ptrace detection consistently triggered due to SELinux security policies that restrict ptrace operations for untrusted apps. This demonstrates that while anti-debug techniques can be effective, they must be tested across different Android versions and security configurations. The detection mechanism correctly identified the ptrace denial and activated the security lockdown protocol.

EL YAMANI OMAYMA
