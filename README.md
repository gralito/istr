# ISTR v1.0.0

Manage issues in the terminal.

## Install / Uninstall

download the repository using  
```sh  
git clone https://github.com/gralito/istr  
cd istr  
make install  
```  

## Quick Start

Navigate into one of your repos or any other directory.  

```sh  
cd <repository>/  
istr track
istr add "my first issue"
```

`track` command initializes a tracker by creating a .istr file in the current working directory.  
`add "<issue content>` creates a line in this file, with the issue informations : status, priority and a tag.  

You can now see the issues attached ot this folder :  
```sh  
istr show  
```  

Issue is created with default values :  
- priority is set to LOW
- tag is set to "default"

you can easily change this values by using the `manage` command.  
```sh  
istr manage <issue number> -p medium  
```  
`-p` option allows you to modify the priority. (low, medium, high)  
`-t` option allows you to modify the tag.  
