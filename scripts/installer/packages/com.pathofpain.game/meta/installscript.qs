function Component() {}

Component.prototype.createOperations = function() {
    component.createOperations();

    if (systemInfo.productType === "windows") {
        // Raccourci dans le menu démarrer
        component.addOperation(
            "CreateShortcut",
            "@TargetDir@/PathOfPain.exe",
            "@StartMenuDir@/Path of Pain.lnk",
            "workingDirectory=@TargetDir@",
            "iconPath=@TargetDir@/PathOfPain.exe",
            "iconId=0",
            "description=Lancer Path of Pain"
        );

        // Raccourci sur le bureau
        component.addOperation(
            "CreateShortcut",
            "@TargetDir@/PathOfPain.exe",
            "@DesktopDir@/Path of Pain.lnk",
            "workingDirectory=@TargetDir@",
            "iconPath=@TargetDir@/PathOfPain.exe",
            "iconId=0",
            "description=Lancer Path of Pain"
        );
    }
}