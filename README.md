# Mouse Control Driver

Signed driver mouse control that works with EAC games like Rust, Fortnite, and others.

# Build

Compile in x64

## Setup

Before use, create the driver service. Create `HKLM\SOFTWARE\FilterDevices` and add a REG_SZ value named `MouseDevice` containing the device path of your mouse from Device Manager as shown in the image below.

<img width="1031" height="750" alt="image" src="https://github.com/user-attachments/assets/977ba398-4bbc-4d1c-88fd-a85e2945c15c" />

## Usage

- `um::open()` - open the driver
- `um::move(x, y)` - move the mouse by (x, y)
- `um::close()` - close the driver 
