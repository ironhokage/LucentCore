# LucentCore

The internal base for Lucent Engine, and the Wolframe suite of simulation engines.

## API Documentation

The public engine and application interfaces use Doxygen comments. Install Doxygen, then run this from the repository root:

```sh
sudo pacman -S doxygen graphviz
doxygen Doxyfile
```

Doxygen writes the HTML reference to `docs/generated/api/html/`; open `docs/generated/api/html/index.html` in a browser. Re-run `doxygen Doxyfile` after changing documented code. Graphviz enables generated class diagrams.

To check or customize the configuration, edit `Doxyfile`. Doxygen's tutorial and command reference are available at [doxygen.nl](https://www.doxygen.nl/manual/).
