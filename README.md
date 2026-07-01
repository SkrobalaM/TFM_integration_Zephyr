# Installation

```sh
mkdir ~/Documents/zephyr_project/
cd ~/Documents/zephyr_project/

python3 -m venv .venv
. .venv/bin/activate
python -m pip west

git clone https://github.com/SkrobalaM/TFM_integration_Zephyr.git
west init -l TFM_integration_Zephyr
west update
west zephyr-export
west packages pip --install

cd zephyr
west sdk install
cd ..

export ZEPHYR_BASE="$(pwd)/zephyr"
```

# Build/Flash the None secure world app

For the FRDMrw612 non-secure application core:

```sh
west build -p always -b frdm_rw612/rw612/ns TFM_integration_Zephyr/ns_app
west flash
```
