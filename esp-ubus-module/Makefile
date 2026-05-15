include $(TOPDIR)/rules.mk

PKG_NAME:=esp-ubus-module
PKG_RELEASE:=1
PKG_VERSION:=1.0.0

include $(INCLUDE_DIR)/package.mk

define Package/esp-ubus-module
	CATEGORY:=Base system
	TITLE:=tuyad
	DEPENDS:=+libserialport +libubus +libubox +libblobmsg-json +libjson-c
endef

define Package/esp-ubus-module/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_DIR) $(1)/etc/config
	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/build/esp-ubus-module $(1)/usr/bin/
	$(INSTALL_BIN) ./files/esp_ubus_module.init $(1)/etc/init.d/esp_ubus_module
endef

$(eval $(call BuildPackage,esp-ubus-module))
