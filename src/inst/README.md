### Add support for a XDG MIME type

Any XDG MIME type BZR2 should support have to be added to the [supported_mime_types](supported_mime_types) file for
first: this file includes both standard and custom XDG MIME types supported by BZR2

Standard XDG MIME types comes from [freedesktop.org](http://www.freedesktop.org/wiki/Software/shared-mime-info) (usually
installed in **/usr/share/mime/packages/freedesktop.org.xml**).\
Custom XDG MIME types instead are ones added to [x-bzr-player.xml](x-bzr-player.xml) file, which can be both new or
improved version of existing [freedesktop.org](http://www.freedesktop.org/wiki/Software/shared-mime-info) ones

### Before testing changes

In order to properly test changes (eg new XDG MIME type) using [test.sh](test/test.sh)
or [test_samples.sh](test/test_samples.sh):

- copy the (possibly) modified [x-bzr-player.xml](x-bzr-player.xml) file to you XDG MIME packages system dir
- run the **update-mime-database** command to update/reload system mime types
- update the (already installed) **bzr-player.desktop** file (usually located in **/usr/share/applications**) adding the
  new XDG MIME type name to its **MimeType** section

#### example

```
sudo cp inst/x-bzr-player.xml /usr/share/mime/packages &&
sudo update-mime-database /usr/share/mime &&
sudo sed -i '/^MimeType=/s/;$/;audio\/new-mime-type;/' /usr/share/applications/bzr-player.desktop &&
./test/test_samples.sh
```