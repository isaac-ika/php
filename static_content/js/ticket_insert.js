(function(){
	console.log("ticket_insert");

	$('[name=proceso]').change(getSubareas);
	$('[name=categoria]').change(getTipos);
	$('[name=tipo]').change(getSubtipos);

	function getSubareas(){
		console.log("Cambio el area. Buscando subareas...");
		var areaSeleccionada = $('[name=proceso]').val();
		updateAtributos($('[name=categoria]'), areaSeleccionada);
	}

	function getTipos(){
		console.log("Cambio el subarea. Buscando tipos...");
		var subAreaSeleccionada = $('[name=categoria]').val();
		updateAtributos($('[name=tipo]'), subAreaSeleccionada);
	}

	function getSubtipos(){
		console.log("Cambio el tipo. Buscando subtipos...");
		var tipoSeleccionado = $('[name=tipo]').val();
		updateAtributos($('[name=sub_tipo]'), tipoSeleccionado);
	}

	function updateAtributos(objSelect, valorSeleccionado){
		var postRequest = $.post( "./get_atributos.php", { atributo : valorSeleccionado });

		postRequest.done(function(data){
			//console.log(data);
			if(data.status == 'OK'){
				objSelect.empty();
				var optionSeleccione = $('<option></option>').text("Seleccione una opcion");
				objSelect.append(optionSeleccione);
				$.each(data.atributos, function(index){
					var option = $('<option></option>').text(data.atributos[index]);
					objSelect.append(option);
				});
			}
			else{
				alert("Se ha generado un error en el sistema. Por favor intente de nuevo");
				console.error(data);
			}
		});

		postRequest.fail(function(data){
			alert("Se ha generado un error en el sistema. Por favor intente de nuevo");
			console.error(data);
		});
	}

	

	
	
})();