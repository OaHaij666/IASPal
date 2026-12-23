import unreal as u
factory = u.WidgetBlueprintFactory()
widget = u.AssetToolsHelpers.get_asset_tools().create_asset('WBP_IASPal', '/Game/IASPalUI', u.WidgetBlueprint, factory)
assert widget
u.BlueprintEditorLibrary.compile_blueprint(widget)
assert u.EditorAssetLibrary.save_loaded_asset(widget, False)
