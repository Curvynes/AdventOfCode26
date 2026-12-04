
def main
    def barcodeReader(barcode)
        bytes = barcode.bytes
        n = bytes.length
        period = 1

        while period <= n
            pattern = Array.new(period, -1)
            index = 0

            while index < n
                color = bytes[index]

                if color != 63
                    position = index % period
                    previous = pattern[position]

                    if previous == -1
                        pattern[position] = color
                    elsif previous != color
                        break
                    end
                end

                index += 1
            end

            return period if index == n

            period += 1
        end

        n
    end

    def fileReader(fileName)
        File.readlines(fileName, chomp: true)
    rescue SystemCallError, IOError => e
        warn "#{fileName}: #{e.class}: #{e.message}"
        []
    end

    barcode = fileReader("C:\\AdventOfCode26\\Day4\\barcode_big.txt")

    total = 0

    for code in barcode
        result = barcodeReader(code)
        total += result
    end

    puts "#{total}"
end

main
