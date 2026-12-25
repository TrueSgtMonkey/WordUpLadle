extends LineEdit

func _ready() -> void:
	connect("text_changed", on_text_changed)

func on_text_changed(changed_text: String):
	text = changed_text.capitalize()
