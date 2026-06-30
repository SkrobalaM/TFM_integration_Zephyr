# Zephyr 4.4 Workspace

This directory is a local west manifest repository. The manifest pins Zephyr to
`v4.4.0` and imports Zephyr's upstream module manifest, so `west update` installs
the full Zephyr source workspace beside `project/`.

## Install the Workspace in `.`

Run these commands from the workspace root, the directory that contains
`project/`:

```sh
cd /home/maskr/Documents/article

python3 -m venv .venv
. .venv/bin/activate
python -m pip install --upgrade pip west

west init -l project
west update
west zephyr-export
west packages pip --install

cd zephyr
west sdk install
cd ..

export ZEPHYR_BASE="$(pwd)/zephyr"
export ZEPHYR_TOOLCHAIN_VARIANT=zephyr
```

## Build the Hello World App

For the FRDMrw612 non-secure application core:

```sh
LinkServer flash RW612:FRDM-RW612 erase
west build -p always -b frdm_rw612/rw612/ns project/ns_app
```