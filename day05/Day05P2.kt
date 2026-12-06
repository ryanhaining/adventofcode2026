import kotlin.collections.ArrayDeque

private sealed interface Button {
  fun press(current: Long): Long
}

private data class Append(val num: Long) : Button {
  override fun press(current: Long) = current * 10 + num
  companion object {
    fun tryParse(instruction: String): Append? =
    """\[(\d)\]""".toRegex().find(instruction)?.let {
      Append(it.groupValues[1].toLong())
    }
  }
}

private data class Mul(val num: Long): Button {
  override fun press(current: Long) = current * num
  companion object {
    fun tryParse(instruction: String): Mul? =
    """\[\*(\d)\]""".toRegex().find(instruction)?.let {
      Mul(it.groupValues[1].toLong())
    }
  }
}

private data class Div(val num: Long): Button {
  override fun press(current: Long) = current / num
  companion object {
    fun tryParse(instruction: String): Div? =
    """\[/(\d)\]""".toRegex().find(instruction)?.let {
      Div(it.groupValues[1].toLong())
    }
  }
}

private data class Replace(val fromChar: Char, val toChar: Char) : Button {
  override fun press(current: Long) = current.toString().replace(fromChar, toChar).toLong()
  companion object {
    fun tryParse(instruction: String): Replace? =
    """\[(\d)->(\d)\]""".toRegex().find(instruction)?.let {
      Replace(it.groupValues[1][0], it.groupValues[2][0])
    }
  }
}

private object Oct : Button {
  override fun press(current: Long) = current.toString(radix=8).toLong()
  fun tryParse(instruction: String): Button? = if (instruction == "[oct]") {
    Oct
  } else {
    null
  }
  override fun toString() = "Oct"
}

private object Bksp {
  fun tryParse(instruction: String): Button? = if (instruction == "[bksp]") {
    Div(10)
  } else {
    null
  }
}

private val PARSERS: List<(String) -> Button?> = listOf(Append::tryParse, Mul::tryParse, Div::tryParse, Replace::tryParse, Oct::tryParse, Bksp::tryParse)

private fun parse(instruction: String): Button {
  for (parser in PARSERS) {
    parser(instruction)?.let{ return it }
  }
  error("could notparse: $instruction")
}

private fun search(buttons: List<Button>): Long {
  val queue = ArrayDeque<Long>(listOf(0L))
  val visited = mutableSetOf<Long>()
  while (queue.isNotEmpty()) {
    val current = queue.removeFirst()
    if (current < 10_000 && current !in visited) {
      visited.add(current)
      queue.addAll(buttons.map { it.press(current) })
    }
  }
  return visited.sum()
}



fun main() {
  val line = readLine()!!
  val buttons = line.split("""\s+""".toRegex()).map { parse(it) }
  println(search(buttons))
}

