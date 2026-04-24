# ccret

Secret key generator. Generates a secret key between 1 and 512 characters. If this seems pointless then it is - you can also just use this:

```sh
openssl rand -base64 32
```

But that doesn't help me learn C.

## Installation

The installation script will compile the code and symlink to `~/.local/bin/ccret`.

Clone the repo, then:

```sh
sudo chmod +x install.sh
sh install.sh
```

Make sure `~/.local/bin` is on your path:

```sh
export PATH="$HOME/.local/bin:$PATH"
```

## Example

```sh
$ ccret 32
4LnaMwPeprJCGff0wVrZCeLRVKf53lwn
```
